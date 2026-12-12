// Student Information System - CLI
// Week 2: basic skeleton. Only "help", "version" and "ping" work for now.
// CRUD commands (add/list/update/delete) will be implemented in Week 3.

#include <iostream>
#include <string>

#include "db.h"

static const std::string APP_VERSION = "0.2.0";

void printUsage() {
    std::cout << "Student Information System (sis) v" << APP_VERSION << "\n\n"
              << "Usage:\n"
              << "  sis help              Show this message\n"
              << "  sis version           Show version\n"
              << "  sis ping              Test connection to PostgreSQL\n"
              << "\n"
              << "Coming in Week 3:\n"
              << "  sis add --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
              << "  sis delete --id <id>\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 0;
    }

    std::string command = argv[1];

    if (command == "help" || command == "--help" || command == "-h") {
        printUsage();
        return 0;
    }

    if (command == "version" || command == "--version") {
        std::cout << "sis version " << APP_VERSION << std::endl;
        return 0;
    }

    if (command == "ping") {
        std::string error;
        if (testConnection(error)) {
            std::cout << "OK: connected to PostgreSQL" << std::endl;
            return 0;
        }
        std::cerr << "ERROR: could not connect to PostgreSQL: " << error << std::endl;
        return 1;
    }

    if (command == "add" || command == "list" || command == "update" || command == "delete") {
        std::cerr << "'" << command << "' is not implemented yet (planned for Week 3)." << std::endl;
        return 2;
    }

    std::cerr << "Unknown command: " << command << "\n\n";
    printUsage();
    return 1;
}
