#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
#include "Student.h"

bool isValidId(const std::string& id);
bool isValidName(const std::string& name);
bool isValidDepartment(const std::string& department);
bool isValidEmail(const std::string& email);
bool isValidStudent(const Student& student);

#endif