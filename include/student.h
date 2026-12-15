#ifndef SIS_STUDENT_H
#define SIS_STUDENT_H

#include <optional>
#include <string>

// One row of the "students" table
struct Student {
    long id = 0;
    std::string name;
    std::string surname;
    std::string department;
    std::string email;
};

// Fields for "update". Empty optional = do not change that column.
struct StudentUpdate {
    std::optional<std::string> name;
    std::optional<std::string> surname;
    std::optional<std::string> department;
    std::optional<std::string> email;

    bool empty() const {
        return !name && !surname && !department && !email;
    }
};

#endif
