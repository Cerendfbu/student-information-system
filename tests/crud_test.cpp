#include <iostream>
#include <string>
#include <cstdlib>
#include <stdexcept>
#include <vector>
#include "Database.h"

int passed = 0;
int failed = 0;

// Check a test result
void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << std::endl;
        passed++;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        failed++;
    }
}

// Read an environment variable
std::string getEnv(const char* name) {
    const char* value = std::getenv(name);

    if (value == nullptr) {
        throw std::runtime_error(
            std::string("Missing environment variable: ") + name);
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

// Find a student by ID
bool studentExists(const std::vector<Student>& students,
                   const std::string& id) {
    for (const Student& student : students) {
        if (student.id == id) {
            return true;
        }
    }

    return false;
}

int main() {
    std::cout << "Running database integration tests..."
              << std::endl;
    std::cout << "--------------------------------"
              << std::endl;

    try {
        // Only allow tests on the dedicated test database
        if (getEnv("POSTGRES_DB") != "sis_test_db") {
            throw std::runtime_error(
                "Integration tests require sis_test_db.");
        }

        std::string connectionString =
            "host=" + quoteValue(getEnv("DB_HOST")) +
            " port=" + quoteValue(getEnv("DB_PORT")) +
            " dbname=" + quoteValue(getEnv("POSTGRES_DB")) +
            " user=" + quoteValue(getEnv("POSTGRES_USER")) +
            " password=" + quoteValue(getEnv("POSTGRES_PASSWORD")) +
            " connect_timeout=5";

        Database db(connectionString);

        // Test 1: Database initialization
        db.initialize();
        check(db.listStudents().empty(),
              "Initialize empty student table");

        Student student{
            "900001",
            "Alice",
            "Smith",
            "Computer Engineering",
            "alice@example.com"
        };

        // Test 2: Insert
        db.addStudent(student);
        check(studentExists(db.listStudents(), student.id),
              "Insert student");

        // Test 3: List
        std::vector<Student> students = db.listStudents();

        check(students.size() == 1 &&
              students[0].id == student.id &&
              students[0].firstName == student.firstName &&
              students[0].lastName == student.lastName &&
              students[0].department == student.department &&
              students[0].email == student.email,
              "List student records");

        // Test 4: Update
        student.department = "Software Engineering";

        bool updated = db.updateStudent(student);
        students = db.listStudents();

        check(updated &&
              students.size() == 1 &&
              students[0].department == "Software Engineering",
              "Update student");

        // Test 5: Duplicate student ID
        bool duplicateRejected = false;

        try {
            db.addStudent(student);
        } catch (const pqxx::unique_violation&) {
            duplicateRejected = true;
        }

        check(duplicateRejected,
              "Reject duplicate student ID");

        // Test 6: Duplicate email
        Student duplicateEmail{
            "900002",
            "Bob",
            "Brown",
            "Mechanical Engineering",
            "alice@example.com"
        };

        bool emailRejected = false;

        try {
            db.addStudent(duplicateEmail);
        } catch (const pqxx::unique_violation&) {
            emailRejected = true;
        }

        check(emailRejected,
              "Reject duplicate email address");

        // Test 7: Transaction rollback
        students = db.listStudents();

        check(duplicateRejected &&
              emailRejected &&
              students.size() == 1 &&
              students[0].id == student.id &&
              students[0].department == student.department &&
              !studentExists(students, "900002"),
              "Rollback failed insert operations");

        // Test 8: Update missing student
        Student missingStudent{
            "999999",
            "Test",
            "Student",
            "Computer Engineering",
            "missing@example.com"
        };

        check(!db.updateStudent(missingStudent),
              "Update non-existing student");

        // Test 9: Delete missing student
        check(!db.deleteStudent("999999"),
              "Delete non-existing student");

        // Test 10: Delete existing student
        bool deleted = db.deleteStudent(student.id);

        check(deleted &&
              !studentExists(db.listStudents(), student.id),
              "Delete student");

    } catch (const std::exception&) {
        std::cerr << "[FAIL] Integration test execution failed."
                  << std::endl;
        failed++;
    }

    std::cout << "--------------------------------"
              << std::endl;
    std::cout << "Total tests: " << passed + failed
              << std::endl;
    std::cout << "Passed: " << passed << std::endl;
    std::cout << "Failed: " << failed << std::endl;

    return failed == 0 ? 0 : 1;
}