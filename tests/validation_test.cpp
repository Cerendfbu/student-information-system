#include <iostream>
#include <string>
#include "Validation.h"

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

int main() {
    std::cout << "Running validation unit tests..." << std::endl;
    std::cout << "--------------------------------" << std::endl;

    // Student ID tests
    check(isValidId("1001"), "Valid student ID");
    check(!isValidId("123abc"), "Invalid student ID");

    // Student name tests
    check(isValidName("Alice"), "Valid student name");
    check(!isValidName("Alice123"), "Invalid student name");

    // Department tests
    check(isValidDepartment("Computer Engineering"),
          "Valid department");
    check(!isValidDepartment(""), "Empty department");

    // Email tests
    check(isValidEmail("alice@example.com"),
          "Valid email address");
    check(!isValidEmail("alice123"),
          "Invalid email address");

    // Display test results
    std::cout << "--------------------------------" << std::endl;
    std::cout << "Total tests: " << passed + failed << std::endl;
    std::cout << "Passed: " << passed << std::endl;
    std::cout << "Failed: " << failed << std::endl;

    return failed == 0 ? 0 : 1;
}