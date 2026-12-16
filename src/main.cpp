// Student Information System - CLI
// Commands: add, list, update, delete (+ help, version, ping)

#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "db.h"
#include "logger.h"
#include "student_repository.h"
#include "validation.h"

static const std::string APP_VERSION = "1.0.0";

// Exit codes
static const int EXIT_OK = 0;
static const int EXIT_USAGE = 1;     // wrong command or wrong input
static const int EXIT_DB_ERROR = 2;  // database problem

void printUsage() {
    std::cout << "Student Information System (sis) v" << APP_VERSION << "\n\n"
              << "Usage:\n"
              << "  sis add --id <id> --name <name> --surname <surname> --dept <dept> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]\n"
              << "  sis delete --id <id>\n"
              << "  sis ping              Test connection to PostgreSQL\n"
              << "  sis version           Show version\n"
              << "  sis help              Show this message\n";
}

// Pads text with spaces to 'width' characters.
// std::setw counts bytes, so Turkish letters (2 bytes in UTF-8) would break the table.
std::string pad(const std::string& text, size_t width) {
    size_t chars = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) chars++;  // count only the first byte of each character
    }
    return chars >= width ? text + " " : text + std::string(width - chars, ' ');
}

// Throws if an option that the command does not know is given (e.g. typo --emial)
void checkAllowed(const std::map<std::string, std::string>& opts,
                  const std::vector<std::string>& allowed) {
    for (const auto& kv : opts) {
        bool found = false;
        for (const auto& a : allowed) {
            if (kv.first == a) found = true;
        }
        if (!found) {
            throw ValidationError("unknown option --" + kv.first);
        }
    }
}

std::string required(const std::map<std::string, std::string>& opts, const std::string& key) {
    auto it = opts.find(key);
    if (it == opts.end()) {
        throw ValidationError("missing required option --" + key);
    }
    return it->second;
}

int cmdAdd(StudentRepository& repo, const std::map<std::string, std::string>& opts) {
    checkAllowed(opts, {"id", "name", "surname", "dept", "email"});

    Student s;
    s.id = parseId(required(opts, "id"));
    s.name = required(opts, "name");
    s.surname = required(opts, "surname");
    s.department = required(opts, "dept");
    s.email = required(opts, "email");
    validateStudent(s);

    repo.add(s);
    logger::info("added student id=" + std::to_string(s.id));
    std::cout << "Student " << s.id << " added." << std::endl;
    return EXIT_OK;
}

int cmdList(StudentRepository& repo, const std::map<std::string, std::string>& opts) {
    checkAllowed(opts, {});

    std::vector<Student> students = repo.listAll();
    logger::info("listed " + std::to_string(students.size()) + " students");

    if (students.empty()) {
        std::cout << "No students found." << std::endl;
        return EXIT_OK;
    }

    std::cout << pad("ID", 10) << pad("NAME", 16) << pad("SURNAME", 16) << pad("DEPT", 10)
              << "EMAIL" << "\n"
              << std::string(80, '-') << "\n";
    for (const auto& s : students) {
        std::cout << pad(std::to_string(s.id), 10) << pad(s.name, 16) << pad(s.surname, 16)
                  << pad(s.department, 10) << s.email << "\n";
    }
    std::cout << students.size() << " student(s)." << std::endl;
    return EXIT_OK;
}

int cmdUpdate(StudentRepository& repo, const std::map<std::string, std::string>& opts) {
    checkAllowed(opts, {"id", "name", "surname", "dept", "email"});

    long id = parseId(required(opts, "id"));
    StudentUpdate changes;
    if (opts.count("name")) {
        validateName("name", opts.at("name"));
        changes.name = opts.at("name");
    }
    if (opts.count("surname")) {
        validateName("surname", opts.at("surname"));
        changes.surname = opts.at("surname");
    }
    if (opts.count("dept")) {
        validateDepartment(opts.at("dept"));
        changes.department = opts.at("dept");
    }
    if (opts.count("email")) {
        validateEmail(opts.at("email"));
        changes.email = opts.at("email");
    }
    if (changes.empty()) {
        throw ValidationError("nothing to update: give at least one of --name, --surname, --dept, --email");
    }

    repo.update(id, changes);
    logger::info("updated student id=" + std::to_string(id));
    std::cout << "Student " << id << " updated." << std::endl;
    return EXIT_OK;
}

int cmdDelete(StudentRepository& repo, const std::map<std::string, std::string>& opts) {
    checkAllowed(opts, {"id"});

    long id = parseId(required(opts, "id"));
    repo.remove(id);
    logger::info("deleted student id=" + std::to_string(id));
    std::cout << "Student " << id << " deleted." << std::endl;
    return EXIT_OK;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return EXIT_OK;
    }

    std::string command = argv[1];

    if (command == "help" || command == "--help" || command == "-h") {
        printUsage();
        return EXIT_OK;
    }
    if (command == "version" || command == "--version") {
        std::cout << "sis version " << APP_VERSION << std::endl;
        return EXIT_OK;
    }
    if (command == "ping") {
        std::string error;
        if (testConnection(error)) {
            logger::info("ping ok");
            std::cout << "OK: connected to PostgreSQL" << std::endl;
            return EXIT_OK;
        }
        logger::error("could not connect to PostgreSQL: " + error);
        return EXIT_DB_ERROR;
    }

    if (command != "add" && command != "list" && command != "update" && command != "delete") {
        std::cerr << "Unknown command: " << command << "\n\n";
        printUsage();
        return EXIT_USAGE;
    }

    try {
        // Check the input before opening a database connection
        std::map<std::string, std::string> opts = parseOptions(argc, argv, 2);

        pqxx::connection conn(buildConnectionString());
        StudentRepository repo(conn);
        repo.createTableIfMissing();

        if (command == "add") return cmdAdd(repo, opts);
        if (command == "list") return cmdList(repo, opts);
        if (command == "update") return cmdUpdate(repo, opts);
        return cmdDelete(repo, opts);

    } catch (const ValidationError& e) {
        logger::error(command + ": " + e.what());
        return EXIT_USAGE;
    } catch (const RepositoryError& e) {
        logger::error(command + ": " + e.what());
        return EXIT_USAGE;
    } catch (const pqxx::broken_connection& e) {
        // Keep only the first line of the libpq message (e.g. "password authentication failed")
        std::string reason = e.what();
        reason = reason.substr(0, reason.find('\n'));
        logger::error("cannot connect to the database: " + reason +
                      " (is it running? check ./scripts/status.sh)");
        return EXIT_DB_ERROR;
    } catch (const pqxx::sql_error& e) {
        logger::error(command + ": database error: " + e.what());
        return EXIT_DB_ERROR;
    } catch (const std::exception& e) {
        logger::error(command + ": unexpected error: " + e.what());
        return EXIT_DB_ERROR;
    }
}
