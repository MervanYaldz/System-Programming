#ifndef SIS_DB_H
#define SIS_DB_H

#include <string>

// Builds the connection string from environment variables:
// DB_HOST, DB_PORT, DB_NAME, DB_USER, DB_PASSWORD
std::string buildConnectionString();

// Tries to open a connection and run "SELECT 1".
// Returns true on success, otherwise fills 'error' and returns false.
bool testConnection(std::string& error);

#endif
