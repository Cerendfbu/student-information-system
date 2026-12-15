#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <string>
#include <vector>
#include "Student.h"

class Database {
private:
    pqxx::connection connection;

public:
    explicit Database(const std::string& connectionInfo);

    void initialize();

    void addStudent(const Student& student);

    std::vector<Student> listStudents();

    bool updateStudent(const Student& student);

    bool deleteStudent(const std::string& id);
};

#endif