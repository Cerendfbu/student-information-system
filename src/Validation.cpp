#include "Validation.h"
#include <algorithm>
#include <cctype>
#include <regex>

// Validate student ID
bool isValidId(const std::string& id) {
    return !id.empty() &&
           id.length() <= 20 &&
           std::all_of(id.begin(), id.end(),
               [](unsigned char ch) {
                   return std::isdigit(ch) != 0;
               });
}

// Validate first and last names
bool isValidName(const std::string& name) {
    return !name.empty() &&
           name.length() <= 100 &&
           name.find_first_not_of(" \t\r\n") !=
               std::string::npos &&
           std::none_of(name.begin(), name.end(),
               [](unsigned char ch) {
                   return std::isdigit(ch) != 0 ||
                          std::iscntrl(ch) != 0;
               });
}

// Validate department
bool isValidDepartment(const std::string& department) {
    return !department.empty() &&
           department.length() <= 100 &&
           department.find_first_not_of(" \t\r\n") !=
               std::string::npos;
}

// Validate email format
bool isValidEmail(const std::string& email) {
    static const std::regex pattern(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)"
    );

    return email.length() <= 255 &&
           std::regex_match(email, pattern);
}

// Validate all student information
bool isValidStudent(const Student& student) {
    return isValidId(student.id) &&
           isValidName(student.firstName) &&
           isValidName(student.lastName) &&
           isValidDepartment(student.department) &&
           isValidEmail(student.email);
}