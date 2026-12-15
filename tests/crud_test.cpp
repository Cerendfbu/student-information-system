#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <algorithm>
#include "Database.h"

std::string getEnv(const char* name) {
    const char* value = std::getenv(name);

    if (value == nullptr || *value == '\0') {
        throw std::runtime_error("Missing environment variable.");
    }

    return value;
}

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

int main() {
    try {
        std::string connectionInfo =
            "host=" + quoteValue(getEnv("DB_HOST")) +
            " port=" + quoteValue(getEnv("DB_PORT")) +
            " dbname=" + quoteValue(getEnv("POSTGRES_DB")) +
            " user=" + quoteValue(getEnv("POSTGRES_USER")) +
            " password=" + quoteValue(getEnv("POSTGRES_PASSWORD")) +
            " connect_timeout=5";

        Database db(connectionInfo);
        db.initialize();

        Student student = {
            "TEST1001",
            "Alice",
            "Smith",
            "Computer Engineering",
            "alice.test@example.com"
        };

        // Test student insertion
        db.addStudent(student);
        std::cout << "INSERT: Passed" << std::endl;

        // Test student listing
        auto students = db.listStudents();

        auto found = std::find_if(
            students.begin(), students.end(),
            [&](const Student& s) {
                return s.id == student.id &&
                       s.email == student.email;
            }
        );

        if (found == students.end()) {
            throw std::runtime_error("Student not found.");
        }

        std::cout << "LIST: Passed" << std::endl;
        std::cout << found->id << " | "
                  << found->firstName << " | "
                  << found->lastName << " | "
                  << found->department << " | "
                  << found->email << std::endl;

        // Test student update
        student.department = "Software Engineering";

        if (!db.updateStudent(student)) {
            throw std::runtime_error("Update failed.");
        }

        students = db.listStudents();

        found = std::find_if(
            students.begin(), students.end(),
            [&](const Student& s) {
                return s.id == student.id &&
                       s.department == student.department;
            }
        );

        if (found == students.end()) {
            throw std::runtime_error("Updated data not found.");
        }

        std::cout << "UPDATE: Passed" << std::endl;

        // Test student deletion
        if (!db.deleteStudent(student.id)) {
            throw std::runtime_error("Delete failed.");
        }

        students = db.listStudents();

        found = std::find_if(
            students.begin(), students.end(),
            [&](const Student& s) {
                return s.id == student.id;
            }
        );

        if (found != students.end()) {
            throw std::runtime_error("Student was not deleted.");
        }

        std::cout << "DELETE: Passed" << std::endl;
        std::cout << "All CRUD tests passed." << std::endl;

        return 0;

    } catch (const std::exception&) {
        std::cerr << "CRUD test failed." << std::endl;
        return 1;
    }
}