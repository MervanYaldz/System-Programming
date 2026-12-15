// Unit tests for input validation (no database needed)

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "validation.h"

namespace {

// Builds an argv array from strings, like the shell would
struct Args {
    std::vector<std::string> items;
    std::vector<char*> argv;

    explicit Args(std::vector<std::string> list) : items(std::move(list)) {
        for (auto& s : items) argv.push_back(s.data());
    }
    int argc() const { return static_cast<int>(argv.size()); }
};

Student validStudent() {
    Student s;
    s.id = 1001;
    s.name = "Ali";
    s.surname = "Yilmaz";
    s.department = "CSE";
    s.email = "ali@school.edu";
    return s;
}

}  // namespace

// ---------- parseOptions ----------

TEST(ParseOptions, ReadsKeyValuePairs) {
    Args a({"sis", "add", "--id", "1001", "--name", "Ali"});
    auto opts = parseOptions(a.argc(), a.argv.data(), 2);
    ASSERT_EQ(opts.size(), 2u);
    EXPECT_EQ(opts["id"], "1001");
    EXPECT_EQ(opts["name"], "Ali");
}

TEST(ParseOptions, RejectsOptionWithoutValue) {
    Args a({"sis", "add", "--id"});
    EXPECT_THROW(parseOptions(a.argc(), a.argv.data(), 2), ValidationError);
}

TEST(ParseOptions, RejectsArgumentWithoutDashes) {
    Args a({"sis", "add", "id", "1001"});
    EXPECT_THROW(parseOptions(a.argc(), a.argv.data(), 2), ValidationError);
}

TEST(ParseOptions, RejectsDuplicateOption) {
    Args a({"sis", "add", "--id", "1", "--id", "2"});
    EXPECT_THROW(parseOptions(a.argc(), a.argv.data(), 2), ValidationError);
}

// ---------- parseId ----------

TEST(ParseId, AcceptsPositiveNumber) {
    EXPECT_EQ(parseId("1001"), 1001);
}

TEST(ParseId, RejectsInvalidValues) {
    EXPECT_THROW(parseId(""), ValidationError);
    EXPECT_THROW(parseId("0"), ValidationError);
    EXPECT_THROW(parseId("-5"), ValidationError);
    EXPECT_THROW(parseId("12a"), ValidationError);
    EXPECT_THROW(parseId("1234567890"), ValidationError);  // more than 9 digits
}

// ---------- names, department, email ----------

TEST(ValidateName, AcceptsLettersAndTurkishCharacters) {
    EXPECT_NO_THROW(validateName("name", "Ali"));
    EXPECT_NO_THROW(validateName("name", "Ayşe Gül"));
    EXPECT_NO_THROW(validateName("surname", "Çelik-Öztürk"));
}

TEST(ValidateName, RejectsEmptyDigitsAndTooLong) {
    EXPECT_THROW(validateName("name", ""), ValidationError);
    EXPECT_THROW(validateName("name", "Ali1"), ValidationError);
    EXPECT_THROW(validateName("name", std::string(51, 'a')), ValidationError);
}

TEST(ValidateDepartment, RejectsEmptyAndTooLong) {
    EXPECT_NO_THROW(validateDepartment("CSE"));
    EXPECT_THROW(validateDepartment(""), ValidationError);
    EXPECT_THROW(validateDepartment(std::string(51, 'X')), ValidationError);
}

TEST(ValidateEmail, AcceptsValidAddresses) {
    EXPECT_NO_THROW(validateEmail("ali@school.edu"));
    EXPECT_NO_THROW(validateEmail("ali.yilmaz+cse@mail.school.edu.tr"));
}

TEST(ValidateEmail, RejectsInvalidAddresses) {
    EXPECT_THROW(validateEmail(""), ValidationError);
    EXPECT_THROW(validateEmail("ali"), ValidationError);
    EXPECT_THROW(validateEmail("ali@school"), ValidationError);
    EXPECT_THROW(validateEmail("ali @school.edu"), ValidationError);
}

// ---------- whole student ----------

TEST(ValidateStudent, AcceptsValidStudent) {
    EXPECT_NO_THROW(validateStudent(validStudent()));
}

TEST(ValidateStudent, RejectsStudentWithBadField) {
    Student s = validStudent();
    s.id = 0;
    EXPECT_THROW(validateStudent(s), ValidationError);

    s = validStudent();
    s.email = "not-an-email";
    EXPECT_THROW(validateStudent(s), ValidationError);
}
