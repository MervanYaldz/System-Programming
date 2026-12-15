// Unit tests for building the connection string from environment variables

#include <gtest/gtest.h>

#include <cstdlib>
#include <string>

#include "db.h"

namespace {

const char* kVars[] = {"DB_HOST", "DB_PORT", "DB_NAME", "DB_USER", "DB_PASSWORD"};

// Saves the DB_* variables before each test and puts them back after,
// so these tests do not change the environment of other tests.
class ConnectionStringTest : public ::testing::Test {
protected:
    void SetUp() override {
        for (int i = 0; i < 5; i++) {
            const char* v = std::getenv(kVars[i]);
            saved_[i] = v ? v : "";
            had_[i] = v != nullptr;
            unsetenv(kVars[i]);
        }
    }
    void TearDown() override {
        for (int i = 0; i < 5; i++) {
            if (had_[i]) {
                setenv(kVars[i], saved_[i].c_str(), 1);
            } else {
                unsetenv(kVars[i]);
            }
        }
    }

private:
    std::string saved_[5];
    bool had_[5] = {};
};

}  // namespace

TEST_F(ConnectionStringTest, UsesDefaultsWhenNothingIsSet) {
    std::string cs = buildConnectionString();
    EXPECT_NE(cs.find("host=localhost"), std::string::npos);
    EXPECT_NE(cs.find("port=5432"), std::string::npos);
    EXPECT_NE(cs.find("dbname=sisdb"), std::string::npos);
    EXPECT_NE(cs.find("user=sisuser"), std::string::npos);
}

TEST_F(ConnectionStringTest, UsesEnvironmentVariables) {
    setenv("DB_HOST", "sis-db", 1);
    setenv("DB_PORT", "6543", 1);
    setenv("DB_NAME", "otherdb", 1);
    setenv("DB_USER", "bob", 1);
    setenv("DB_PASSWORD", "secret", 1);

    std::string cs = buildConnectionString();
    EXPECT_NE(cs.find("host=sis-db"), std::string::npos);
    EXPECT_NE(cs.find("port=6543"), std::string::npos);
    EXPECT_NE(cs.find("dbname=otherdb"), std::string::npos);
    EXPECT_NE(cs.find("user=bob"), std::string::npos);
    EXPECT_NE(cs.find("password=secret"), std::string::npos);
}
