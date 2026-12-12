#include "db.h"

#include <cstdlib>
#include <pqxx/pqxx>

// Small helper: read env variable or use a default value
static std::string getEnvOr(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    if (value == nullptr || std::string(value).empty()) {
        return fallback;
    }
    return value;
}

std::string buildConnectionString() {
    std::string host = getEnvOr("DB_HOST", "localhost");
    std::string port = getEnvOr("DB_PORT", "5432");
    std::string name = getEnvOr("DB_NAME", "sisdb");
    std::string user = getEnvOr("DB_USER", "sisuser");
    std::string pass = getEnvOr("DB_PASSWORD", "");

    return "host=" + host + " port=" + port + " dbname=" + name +
           " user=" + user + " password=" + pass;
}

bool testConnection(std::string& error) {
    try {
        pqxx::connection conn(buildConnectionString());
        pqxx::work txn(conn);
        txn.exec("SELECT 1");
        txn.commit();
        return true;
    } catch (const std::exception& e) {
        error = e.what();
        return false;
    }
}
