#include "validation.h"

#include <cctype>
#include <regex>

std::map<std::string, std::string> parseOptions(int argc, char* argv[], int start) {
    std::map<std::string, std::string> options;

    for (int i = start; i < argc; i += 2) {
        std::string key = argv[i];
        if (key.rfind("--", 0) != 0 || key.size() <= 2) {
            throw ValidationError("expected an option like --id, got '" + key + "'");
        }
        key = key.substr(2);

        if (i + 1 >= argc) {
            throw ValidationError("option --" + key + " needs a value");
        }
        if (options.count(key) != 0) {
            throw ValidationError("option --" + key + " is given more than once");
        }
        options[key] = argv[i + 1];
    }
    return options;
}

long parseId(const std::string& text) {
    if (text.empty() || text.size() > 9) {
        throw ValidationError("id must be a number with 1 to 9 digits");
    }
    for (char c : text) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            throw ValidationError("id must contain only digits, got '" + text + "'");
        }
    }
    long id = std::stol(text);
    if (id <= 0) {
        throw ValidationError("id must be greater than 0");
    }
    return id;
}

void validateName(const std::string& field, const std::string& value) {
    if (value.empty()) {
        throw ValidationError(field + " cannot be empty");
    }
    if (value.size() > 50) {
        throw ValidationError(field + " is too long (max 50 characters)");
    }
    for (unsigned char c : value) {
        // Letters, space, '-' and apostrophe are allowed.
        // Bytes >= 128 are allowed so Turkish letters (UTF-8) like ç, ş, ğ work.
        bool ok = std::isalpha(c) || c == ' ' || c == '-' || c == '\'' || c >= 128;
        if (!ok) {
            throw ValidationError(field + " can only contain letters, spaces, hyphens and apostrophes");
        }
    }
}

void validateDepartment(const std::string& value) {
    if (value.empty()) {
        throw ValidationError("department cannot be empty");
    }
    if (value.size() > 50) {
        throw ValidationError("department is too long (max 50 characters)");
    }
}

void validateEmail(const std::string& value) {
    // Simple check: something@something.something, no spaces
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    if (value.size() > 100 || !std::regex_match(value, pattern)) {
        throw ValidationError("invalid email address: '" + value + "'");
    }
}

void validateStudent(const Student& s) {
    if (s.id <= 0) {
        throw ValidationError("id must be greater than 0");
    }
    validateName("name", s.name);
    validateName("surname", s.surname);
    validateDepartment(s.department);
    validateEmail(s.email);
}
