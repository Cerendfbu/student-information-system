#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include <map>
#include <filesystem>
#include "Database.h"
#include "Validation.h"

// Read environment variables
std::string getEnv(const char* name) {
    const char* value = std::getenv(name);

    if (value == nullptr || *value == '\0') {
        throw std::runtime_error(
            std::string("Missing environment variable: ") + name
        );
    }

    return value;
}

// Escape database connection values
std::string quoteValue(const std::string& value) {
    std::string result = "'";

    for (char ch : value) {
        if (ch == '\'' || ch == '\\') {
            result += '\\';
        }
        result += ch;
    }

    return result + "'";
}

// Write application events to the log file
void logMessage(const std::string& level,
                const std::string& message) {
    std::error_code error;
    std::filesystem::create_directories("logs", error);

    std::ofstream log("logs/sis.log", std::ios::app);

    if (log.is_open()) {
        std::time_t now = std::time(nullptr);
        log << std::ctime(&now);
        log << level << ": " << message << std::endl;
    }
}

void logError(const std::string& message) {
    logMessage("ERROR", message);
}

void logInfo(const std::string& message) {
    logMessage("INFO", message);
}

// Display the main menu
void showMenu() {
    std::cout << "\n================================\n";
    std::cout << "   Student Information System\n";
    std::cout << "================================\n";
    std::cout << "1. Add Student\n";
    std::cout << "2. List Students\n";
    std::cout << "3. Update Student\n";
    std::cout << "4. Delete Student\n";
    std::cout << "0. Exit\n";
    std::cout << "================================\n";
    std::cout << "Enter your choice: ";
}

// Read input from the user
std::string readInput(const std::string& message) {
    std::string value;
    std::cout << message;

    if (!std::getline(std::cin, value)) {
        throw std::runtime_error("Input ended.");
    }

    return value;
}

// Validate student information
void validateStudent(const Student& student) {
    if (!isValidId(student.id)) {
        throw std::runtime_error("Invalid student ID.");
    }

    if (!isValidName(student.firstName) ||
        !isValidName(student.lastName)) {
        throw std::runtime_error("Invalid student name.");
    }

    if (!isValidDepartment(student.department)) {
        throw std::runtime_error("Invalid department.");
    }

    if (!isValidEmail(student.email)) {
        throw std::runtime_error("Invalid email address.");
    }
}

// Read student information from the menu
Student readStudent() {
    Student student;

    student.id = readInput("Enter student ID: ");
    student.firstName = readInput("Enter first name: ");
    student.lastName = readInput("Enter last name: ");
    student.department = readInput("Enter department: ");
    student.email = readInput("Enter email: ");

    validateStudent(student);

    return student;
}

// Display all student records
void displayStudents(Database& db) {
    std::vector<Student> students = db.listStudents();

    logInfo("Student records listed.");

    if (students.empty()) {
        std::cout << "No students found.\n";
        return;
    }

    std::cout << "\n--- Student Records ---\n";

    for (const Student& student : students) {
        std::cout << "ID: " << student.id << "\n";
        std::cout << "Name: " << student.firstName
                  << " " << student.lastName << "\n";
        std::cout << "Department: "
                  << student.department << "\n";
        std::cout << "Email: " << student.email << "\n";
        std::cout << "------------------------------\n";
    }

    std::cout << "Total students: "
              << students.size() << "\n";
}

// Add a student
void addStudent(Database& db, const Student& student) {
    validateStudent(student);
    db.addStudent(student);

    std::cout << "Student added successfully.\n";
    logInfo("Student added successfully.");
}

// Update a student
bool updateStudent(Database& db, const Student& student) {
    validateStudent(student);

    if (db.updateStudent(student)) {
        std::cout << "Student updated successfully.\n";
        logInfo("Student updated successfully.");
        return true;
    }

    std::cout << "Student not found.\n";
    logInfo("Update failed: student not found.");
    return false;
}

// Delete a student
bool deleteStudent(Database& db, const std::string& id) {
    if (!isValidId(id)) {
        throw std::runtime_error("Invalid student ID.");
    }

    if (db.deleteStudent(id)) {
        std::cout << "Student deleted successfully.\n";
        logInfo("Student deleted successfully.");
        return true;
    }

    std::cout << "Student not found.\n";
    logInfo("Deletion failed: student not found.");
    return false;
}

// Show command-line usage
void showHelp() {
    std::cout << "Usage:\n";
    std::cout << "  ./sis\n";
    std::cout << "  ./sis add --id ID --name NAME "
              << "--surname SURNAME --dept DEPARTMENT "
              << "--email EMAIL\n";
    std::cout << "  ./sis list\n";
    std::cout << "  ./sis update --id ID "
              << "[--name NAME] [--surname SURNAME] "
              << "[--dept DEPARTMENT] [--email EMAIL]\n";
    std::cout << "  ./sis delete --id ID\n";
    std::cout << "  ./sis --help\n";
}

// Read command-line options
std::map<std::string, std::string> parseOptions(
    int argc, char* argv[]
) {
    std::map<std::string, std::string> options;

    for (int i = 2; i < argc; i += 2) {
        std::string key = argv[i];

        if (key != "--id" &&
            key != "--name" &&
            key != "--surname" &&
            key != "--dept" &&
            key != "--email") {
            throw std::runtime_error("Unknown option: " + key);
        }

        if (i + 1 >= argc ||
            std::string(argv[i + 1]).rfind("--", 0) == 0) {
            throw std::runtime_error(
                "Missing value for " + key
            );
        }

        if (options.count(key) != 0) {
            throw std::runtime_error(
                "Duplicate option: " + key
            );
        }

        options[key] = argv[i + 1];
    }

    return options;
}

// Read a required command-line option
std::string requiredOption(
    const std::map<std::string, std::string>& options,
    const std::string& key
) {
    auto it = options.find(key);

    if (it == options.end()) {
        throw std::runtime_error("Missing option: " + key);
    }

    return it->second;
}

// Execute a command-line operation
int runCommand(Database& db, int argc, char* argv[]) {
    std::string command = argv[1];
    auto options = parseOptions(argc, argv);

    if (command == "add") {
        Student student;

        student.id = requiredOption(options, "--id");
        student.firstName = requiredOption(options, "--name");
        student.lastName = requiredOption(options, "--surname");
        student.department = requiredOption(options, "--dept");
        student.email = requiredOption(options, "--email");

        addStudent(db, student);

    } else if (command == "list") {
        if (!options.empty()) {
            throw std::runtime_error(
                "List does not accept options."
            );
        }

        displayStudents(db);

    } else if (command == "update") {
        std::string id = requiredOption(options, "--id");

        if (!isValidId(id)) {
            throw std::runtime_error("Invalid student ID.");
        }

        if (options.size() == 1) {
            throw std::runtime_error(
                "Provide at least one field to update."
            );
        }

        for (Student student : db.listStudents()) {
            if (student.id == id) {
                if (options.count("--name")) {
                    student.firstName = options.at("--name");
                }

                if (options.count("--surname")) {
                    student.lastName = options.at("--surname");
                }

                if (options.count("--dept")) {
                    student.department = options.at("--dept");
                }

                if (options.count("--email")) {
                    student.email = options.at("--email");
                }

                return updateStudent(db, student) ? 0 : 1;
            }
        }

        std::cout << "Student not found.\n";
        logInfo("Update failed: student not found.");
        return 1;

    } else if (command == "delete") {
        std::string id = requiredOption(options, "--id");

        if (options.size() != 1) {
            throw std::runtime_error(
                "Delete only accepts the student ID."
            );
        }

        return deleteStudent(db, id) ? 0 : 1;

    } else {
        throw std::runtime_error("Unknown command.");
    }

    return 0;
}

// Display errors without exposing database credentials
void handleDuplicateError() {
    std::cerr << "Student ID or email already exists.\n";
    logError("Duplicate student ID or email.");
}

void handleSqlError(const pqxx::sql_error& error) {
    std::cerr << "Database operation failed.\n";
    std::cerr << "SQLSTATE: " << error.sqlstate() << "\n";

    logError("SQL operation failed: " + error.sqlstate());
}

// Run the interactive menu
void runMenu(Database& db) {
    std::string choice;

    while (true) {
        showMenu();

        if (!std::getline(std::cin, choice)) {
            break;
        }

        if (choice == "0") {
            break;
        }

        try {
            if (choice == "1") {
                addStudent(db, readStudent());

            } else if (choice == "2") {
                displayStudents(db);

            } else if (choice == "3") {
                std::cout << "Enter the existing student ID "
                          << "and new information.\n";

                updateStudent(db, readStudent());

            } else if (choice == "4") {
                std::string id =
                    readInput("Enter student ID: ");

                if (!isValidId(id)) {
                    throw std::runtime_error(
                        "Invalid student ID."
                    );
                }

                std::string confirm =
                    readInput("Confirm deletion (y/n): ");

                if (confirm == "y" || confirm == "Y") {
                    deleteStudent(db, id);
                } else {
                    std::cout << "Deletion cancelled.\n";
                    logInfo("Deletion cancelled.");
                }

            } else {
                std::cout
                    << "Invalid choice. Please try again.\n";
            }

        } catch (const pqxx::unique_violation&) {
            handleDuplicateError();

        } catch (const pqxx::sql_error& error) {
            handleSqlError(error);

        } catch (const std::exception& error) {
            std::cerr << "Error: "
                      << error.what() << "\n";

            logError("Student operation failed.");
        }
    }

    std::cout << "Application closed.\n";
}

int main(int argc, char* argv[]) {
    if (argc == 2 &&
        (std::string(argv[1]) == "--help" ||
         std::string(argv[1]) == "-h")) {
        showHelp();
        return 0;
    }

    try {
        // Connect to PostgreSQL
        std::string connectionInfo =
            "host=" + quoteValue(getEnv("DB_HOST")) +
            " port=" + quoteValue(getEnv("DB_PORT")) +
            " dbname=" + quoteValue(getEnv("POSTGRES_DB")) +
            " user=" + quoteValue(getEnv("POSTGRES_USER")) +
            " password=" + quoteValue(getEnv("POSTGRES_PASSWORD")) +
            " connect_timeout=5";

        Database db(connectionInfo);
        db.initialize();

        std::cout << "Database connection successful.\n";
        logInfo("Database connection successful.");

        if (argc > 1) {
            try {
                return runCommand(db, argc, argv);

            } catch (const pqxx::unique_violation&) {
                handleDuplicateError();

            } catch (const pqxx::sql_error& error) {
                handleSqlError(error);

            } catch (const std::exception& error) {
                std::cerr << "Error: "
                          << error.what() << "\n";

                logError("Command-line operation failed.");
            }

            return 1;
        }

        runMenu(db);
        logInfo("Application closed.");

        return 0;

    } catch (const std::exception&) {
        std::cerr << "Application startup failed.\n";
        logError("Application startup failed.");
        return 1;
    }
}