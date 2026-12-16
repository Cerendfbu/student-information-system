#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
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

// Write errors to the log file
void logError(const std::string& message) {
    std::ofstream log("logs/sis.log", std::ios::app);

    if (log.is_open()) {
        std::time_t now = std::time(nullptr);
        log << std::ctime(&now);
        log << "ERROR: " << message << std::endl;
    }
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

// Read and validate student information
Student readStudent() {
    Student student;

    student.id = readInput("Enter student ID: ");
    student.firstName = readInput("Enter first name: ");
    student.lastName = readInput("Enter last name: ");
    student.department = readInput("Enter department: ");
    student.email = readInput("Enter email: ");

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

    return student;
}

// Display all student records
void displayStudents(Database& db) {
    std::vector<Student> students = db.listStudents();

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

int main() {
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

        // Create the table if it does not exist
        db.initialize();

        std::cout << "Database connection successful.\n";

        std::string choice;

        // Main application loop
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
                    Student student = readStudent();
                    db.addStudent(student);

                    std::cout
                        << "Student added successfully.\n";

                } else if (choice == "2") {
                    displayStudents(db);

                } else if (choice == "3") {
                    std::cout
                        << "Enter the existing student ID "
                        << "and new information.\n";

                    Student student = readStudent();

                    if (db.updateStudent(student)) {
                        std::cout
                            << "Student updated successfully.\n";
                    } else {
                        std::cout << "Student not found.\n";
                    }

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
                        if (db.deleteStudent(id)) {
                            std::cout
                                << "Student deleted successfully.\n";
                        } else {
                            std::cout << "Student not found.\n";
                        }
                    } else {
                        std::cout << "Deletion cancelled.\n";
                    }

                } else {
                    std::cout
                        << "Invalid choice. Please try again.\n";
                }

            } catch (const pqxx::unique_violation&) {
                std::cerr
                    << "Student ID or email already exists.\n";

                logError("Duplicate student ID or email.");

  } catch (const pqxx::sql_error& error) {
    std::cerr << "Database operation failed.\n";
    std::cerr << "SQLSTATE: " << error.sqlstate() << "\n";

    logError("SQL operation failed: " + error.sqlstate());

            } catch (const std::exception& error) {
                std::cerr << "Error: "
                          << error.what() << "\n";

                logError("Student operation failed.");
            }
        }

        std::cout << "Application closed.\n";
        return 0;

    } catch (const std::exception&) {
        std::cerr << "Application startup failed.\n";

        logError("Application startup failed.");
        return 1;
    }
}