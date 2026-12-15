#include "student_repository.h"

#include <string>

namespace {

// Turns a unique-constraint error into a message a user can understand
std::string duplicateMessage(const pqxx::unique_violation& e, long id) {
    std::string what = e.what();
    if (what.find("email") != std::string::npos) {
        return "a student with this email already exists";
    }
    return "a student with id " + std::to_string(id) + " already exists";
}

}  // namespace

void StudentRepository::createTableIfMissing() {
    pqxx::work txn(conn_);
    txn.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "  id         INTEGER PRIMARY KEY CHECK (id > 0),"
        "  name       VARCHAR(50)  NOT NULL,"
        "  surname    VARCHAR(50)  NOT NULL,"
        "  department VARCHAR(50)  NOT NULL,"
        "  email      VARCHAR(100) NOT NULL UNIQUE,"
        "  created_at TIMESTAMP    NOT NULL DEFAULT NOW()"
        ")");
    txn.commit();
}

void StudentRepository::add(const Student& s) {
    pqxx::work txn(conn_);
    try {
        // $1..$5 are parameters: values are never pasted into the SQL text,
        // so SQL injection is not possible.
        txn.exec_params(
            "INSERT INTO students (id, name, surname, department, email) "
            "VALUES ($1, $2, $3, $4, $5)",
            s.id, s.name, s.surname, s.department, s.email);
        txn.commit();
    } catch (const pqxx::unique_violation& e) {
        txn.abort();  // rollback
        throw RepositoryError(duplicateMessage(e, s.id));
    }
}

std::vector<Student> StudentRepository::listAll() {
    // Read-only, so no commit is needed
    pqxx::read_transaction txn(conn_);
    pqxx::result rows = txn.exec(
        "SELECT id, name, surname, department, email FROM students ORDER BY id");

    std::vector<Student> students;
    for (const auto& row : rows) {
        Student s;
        s.id = row["id"].as<long>();
        s.name = row["name"].as<std::string>();
        s.surname = row["surname"].as<std::string>();
        s.department = row["department"].as<std::string>();
        s.email = row["email"].as<std::string>();
        students.push_back(s);
    }
    return students;
}

void StudentRepository::update(long id, const StudentUpdate& changes) {
    pqxx::work txn(conn_);
    try {
        // COALESCE(new, old): if a parameter is NULL (option not given), keep the old value
        pqxx::result r = txn.exec_params(
            "UPDATE students SET "
            "  name       = COALESCE($2, name),"
            "  surname    = COALESCE($3, surname),"
            "  department = COALESCE($4, department),"
            "  email      = COALESCE($5, email) "
            "WHERE id = $1",
            id, changes.name, changes.surname, changes.department, changes.email);

        if (r.affected_rows() == 0) {
            txn.abort();
            throw RepositoryError("no student with id " + std::to_string(id));
        }
        txn.commit();
    } catch (const pqxx::unique_violation& e) {
        txn.abort();
        throw RepositoryError(duplicateMessage(e, id));
    }
}

void StudentRepository::remove(long id) {
    pqxx::work txn(conn_);
    pqxx::result r = txn.exec_params("DELETE FROM students WHERE id = $1", id);

    if (r.affected_rows() == 0) {
        txn.abort();
        throw RepositoryError("no student with id " + std::to_string(id));
    }
    txn.commit();
}
