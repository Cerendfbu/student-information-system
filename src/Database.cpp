#include "Database.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

Database::Database(const std::string& connectionInfo)
    : connection(connectionInfo) {
}

// Create the students table
void Database::initialize() {
    std::ifstream file("database/schema.sql");

    if (!file.is_open()) {
        throw std::runtime_error("Schema file not found.");
    }

    std::stringstream schema;
    schema << file.rdbuf();

    pqxx::work transaction(connection);
    transaction.exec(schema.str());
    transaction.commit();
}

// Add a new student
void Database::addStudent(const Student& student) {
    pqxx::work transaction(connection);

    transaction.exec_params(
        "INSERT INTO students "
        "(student_id, first_name, last_name, department, email) "
        "VALUES ($1, $2, $3, $4, $5)",
        student.id,
        student.firstName,
        student.lastName,
        student.department,
        student.email
    );

    transaction.commit();
}

// List all students
std::vector<Student> Database::listStudents() {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec(
        "SELECT student_id, first_name, last_name, "
        "department, email FROM students "
        "ORDER BY student_id"
    );

    std::vector<Student> students;

    for (const auto& row : result) {
        Student student;

        student.id = row["student_id"].as<std::string>();
        student.firstName = row["first_name"].as<std::string>();
        student.lastName = row["last_name"].as<std::string>();
        student.department = row["department"].as<std::string>();
        student.email = row["email"].as<std::string>();

        students.push_back(student);
    }

    transaction.commit();

    return students;
}

// Update an existing student
bool Database::updateStudent(const Student& student) {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec_params(
        "UPDATE students SET first_name = $2, "
        "last_name = $3, department = $4, email = $5 "
        "WHERE student_id = $1",
        student.id,
        student.firstName,
        student.lastName,
        student.department,
        student.email
    );

    bool updated = result.affected_rows() > 0;

    transaction.commit();

    return updated;
}

// Delete a student
bool Database::deleteStudent(const std::string& id) {
    pqxx::work transaction(connection);

    pqxx::result result = transaction.exec_params(
        "DELETE FROM students WHERE student_id = $1",
        id
    );

    bool deleted = result.affected_rows() > 0;

    transaction.commit();

    return deleted;
}