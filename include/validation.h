#ifndef SIS_VALIDATION_H
#define SIS_VALIDATION_H

#include <map>
#include <stdexcept>
#include <string>

#include "student.h"

// Thrown when the user gives wrong input. The message is shown to the user.
class ValidationError : public std::runtime_error {
public:
    explicit ValidationError(const std::string& msg) : std::runtime_error(msg) {}
};

// "--id 1001 --name Ali" -> {"id": "1001", "name": "Ali"}
// argv[start] is the first option. Throws ValidationError on bad format.
std::map<std::string, std::string> parseOptions(int argc, char* argv[], int start);

// Each function throws ValidationError with a clear message if the value is wrong.
long parseId(const std::string& text);
void validateName(const std::string& field, const std::string& value);
void validateDepartment(const std::string& value);
void validateEmail(const std::string& value);

// Checks every field of a new student
void validateStudent(const Student& s);

#endif
