// Integration tests: StudentRepository against a real PostgreSQL database.
//
// They run only when TEST_DB_NAME is set, e.g.
//   TEST_DB_NAME=sisdb_test DB_HOST=localhost DB_USER=sisuser DB_PASSWORD=... ctest --test-dir build
// WARNING: the "students" table in TEST_DB_NAME is emptied before every test,
// so never point it at the real database.

#include <gtest/gtest.h>

#include <cstdlib>
#include <memory>
#include <pqxx/pqxx>
#include <string>

#include "db.h"
#include "student_repository.h"

namespace {

Student makeStudent(long id, const std::string& email) {
    Student s;
    s.id = id;
    s.name = "Ali";
    s.surname = "Yilmaz";
    s.department = "CSE";
    s.email = email;
    return s;
}

class RepositoryTest : public ::testing::Test {
protected:
    void SetUp() override {
        const char* testDb = std::getenv("TEST_DB_NAME");
        if (testDb == nullptr || *testDb == '\0') {
            GTEST_SKIP() << "TEST_DB_NAME is not set, skipping database tests";
        }
        setenv("DB_NAME", testDb, 1);

        conn_ = std::make_unique<pqxx::connection>(buildConnectionString());
        repo_ = std::make_unique<StudentRepository>(*conn_);
        repo_->createTableIfMissing();

        pqxx::work txn(*conn_);
        txn.exec("TRUNCATE students");
        txn.commit();
    }

    std::unique_ptr<pqxx::connection> conn_;
    std::unique_ptr<StudentRepository> repo_;
};

}  // namespace

TEST_F(RepositoryTest, AddAndList) {
    repo_->add(makeStudent(2, "b@school.edu"));
    repo_->add(makeStudent(1, "a@school.edu"));

    auto students = repo_->listAll();
    ASSERT_EQ(students.size(), 2u);
    EXPECT_EQ(students[0].id, 1);  // ordered by id
    EXPECT_EQ(students[0].email, "a@school.edu");
    EXPECT_EQ(students[1].id, 2);
}

TEST_F(RepositoryTest, ListIsEmptyAtStart) {
    EXPECT_TRUE(repo_->listAll().empty());
}

TEST_F(RepositoryTest, DuplicateIdIsRejectedAndRolledBack) {
    repo_->add(makeStudent(1, "a@school.edu"));
    EXPECT_THROW(repo_->add(makeStudent(1, "other@school.edu")), RepositoryError);

    // The failed insert did not change anything
    auto students = repo_->listAll();
    ASSERT_EQ(students.size(), 1u);
    EXPECT_EQ(students[0].email, "a@school.edu");
}

TEST_F(RepositoryTest, DuplicateEmailIsRejected) {
    repo_->add(makeStudent(1, "a@school.edu"));
    EXPECT_THROW(repo_->add(makeStudent(2, "a@school.edu")), RepositoryError);
    EXPECT_EQ(repo_->listAll().size(), 1u);
}

TEST_F(RepositoryTest, UpdateChangesOnlyGivenFields) {
    repo_->add(makeStudent(1, "a@school.edu"));

    StudentUpdate changes;
    changes.email = "new@school.edu";
    repo_->update(1, changes);

    auto s = repo_->listAll().at(0);
    EXPECT_EQ(s.email, "new@school.edu");
    EXPECT_EQ(s.name, "Ali");  // unchanged
    EXPECT_EQ(s.department, "CSE");
}

TEST_F(RepositoryTest, UpdateUnknownIdThrows) {
    StudentUpdate changes;
    changes.name = "Veli";
    EXPECT_THROW(repo_->update(999, changes), RepositoryError);
}

TEST_F(RepositoryTest, UpdateToTakenEmailIsRolledBack) {
    repo_->add(makeStudent(1, "a@school.edu"));
    repo_->add(makeStudent(2, "b@school.edu"));

    StudentUpdate changes;
    changes.name = "Veli";
    changes.email = "a@school.edu";  // belongs to student 1
    EXPECT_THROW(repo_->update(2, changes), RepositoryError);

    // Transaction was rolled back: the name did not change either
    auto students = repo_->listAll();
    EXPECT_EQ(students.at(1).name, "Ali");
    EXPECT_EQ(students.at(1).email, "b@school.edu");
}

TEST_F(RepositoryTest, DeleteRemovesStudent) {
    repo_->add(makeStudent(1, "a@school.edu"));
    repo_->add(makeStudent(2, "b@school.edu"));

    repo_->remove(1);

    auto students = repo_->listAll();
    ASSERT_EQ(students.size(), 1u);
    EXPECT_EQ(students[0].id, 2);
}

TEST_F(RepositoryTest, DeleteUnknownIdThrows) {
    EXPECT_THROW(repo_->remove(999), RepositoryError);
}
