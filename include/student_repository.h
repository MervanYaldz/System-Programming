#ifndef SIS_STUDENT_REPOSITORY_H
#define SIS_STUDENT_REPOSITORY_H

#include <pqxx/pqxx>
#include <stdexcept>
#include <vector>

#include "student.h"

// Thrown for "normal" database problems the user should know about
// (duplicate id, student not found, ...). The message is shown to the user.
class RepositoryError : public std::runtime_error {
public:
    explicit RepositoryError(const std::string& msg) : std::runtime_error(msg) {}
};

// All SQL for the students table is here.
// Every write runs inside its own transaction (pqxx::work):
//   - commit() only when everything went well
//   - if an exception is thrown before commit(), the transaction is rolled back
class StudentRepository {
public:
    explicit StudentRepository(pqxx::connection& conn) : conn_(conn) {}

    void createTableIfMissing();

    void add(const Student& s);
    std::vector<Student> listAll();
    void update(long id, const StudentUpdate& changes);
    void remove(long id);

private:
    pqxx::connection& conn_;
};

#endif
