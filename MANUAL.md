# User Manual

## 1. Introduction

This manual explains how to use the Student
Information System.

The application provides a command-line interface
for managing student records stored in PostgreSQL.

## 2. Starting the Application

Open a terminal in the project directory.

Start the system:

```bash
sudo ./scripts/start.sh
```

Connect to the application container:

```bash
sudo docker attach sis-app
```

If the menu is not visible, press Enter.

## 3. Main Menu

The application provides the following options:

```text
Student Information System

1. Add Student
2. List Students
3. Update Student
4. Delete Student
0. Exit
```

Enter the number of the operation you want to perform.

## 4. Adding a Student

Select option 1 from the main menu.

Enter the required student information.

Example:

```text
Student ID: 2001
First name: Alice
Last name: Smith
Department: Computer Engineering
Email: alice@example.com
```

If all information is valid and unique,
the student is added to the database.

The application returns to the main menu
after the operation.

## 5. Listing Students

Select option 2.

The application displays all stored student records.

Each record contains:

- Student ID
- Full name
- Department
- Email address

The total number of students is also displayed.

If the database is empty, no student records
are displayed.

## 6. Updating a Student

Select option 3.

Enter the ID of the student you want to update.

Enter the updated student information.

Example:

```text
Student ID: 2001
First name: Alice
Last name: Smith
Department: Software Engineering
Email: alice@example.com
```

The student ID is used to identify the existing record.

The application updates the other student fields.

Select option 2 to verify the updated information.

If the student does not exist, the application
reports that the record was not found.

## 7. Deleting a Student

Select option 4.

Enter the student ID.

The application asks for confirmation before
deleting the record.

Enter y or Y to confirm.

Any other response cancels the deletion.

Select option 2 to verify that the student
has been removed.

## 8. Input Validation

The application validates student information
before performing database operations.

| Field | Validation Rule |
|-------|-----------------|
| Student ID | Required, digits only, maximum 20 characters |
| First name | Required, no digits or control characters, maximum 100 characters |
| Last name | Required, no digits or control characters, maximum 100 characters |
| Department | Required, maximum 100 characters |
| Email | Valid email format, maximum 255 characters |

### Invalid Student ID

Example:

```text
123abc
```

The application rejects the input and displays:

```text
Error: Invalid student ID.
```

### Invalid Email Address

Example:

```text
alice123
```

The application rejects the input and displays:

```text
Error: Invalid email address.
```

### Duplicate Records

Student IDs and email addresses must be unique.

If a duplicate record is entered, the application
displays an error message.

### Invalid Menu Choice

Entering an unsupported menu option displays:

```text
Invalid choice. Please try again.
```

The application continues running after invalid
input and returns to the main menu.

## 9. Database Transactions

Database operations use transactions.

Successful write operations are committed
to the database.

If an operation fails, its uncommitted changes
are rolled back.

This helps protect existing student records
from failed database operations.

## 10. Exiting and Detaching

### Exit the Application

Select option 0 from the main menu.

This closes the C++ application and stops
the application container.

To start it again, run:

```bash
sudo ./scripts/start.sh
sudo docker attach sis-app
```

### Detach Without Stopping

To leave the application terminal while keeping
the container running, press:

Ctrl+P followed by Ctrl+Q.

Reconnect using:

```bash
sudo docker attach sis-app
```

## 11. Checking System Status

Run:

```bash
sudo ./scripts/status.sh
```

This command displays information about:

- Application container
- PostgreSQL container
- Docker network
- Database volume

## 12. Stopping the System

Run:

```bash
sudo ./scripts/stop.sh
```

The application and database containers are removed.

The Docker network is also removed.

Student records and error logs are preserved.

To restart the system:

```bash
sudo ./scripts/start.sh
```

## 13. Resetting the System

Run:

```bash
sudo ./scripts/reset.sh
```

WARNING: This operation permanently deletes
all student records stored in the database volume.

The reset operation removes:

- Application container
- PostgreSQL container
- Docker network
- Database volume

Error log files are preserved.

Back up important student records before
resetting the system.

After restarting the system, an empty student
database is initialized automatically.

## 14. Error Logging

Application errors are recorded with timestamps.

The log file is stored at:

```text
logs/sis.log
```

View error logs using:

```bash
sudo cat logs/sis.log
```

Example log entry:

```text
ERROR: Duplicate student ID or email.
```

Log files are preserved when the application
container is removed or recreated.

## 15. Example Usage Scenario

The following scenario demonstrates the main
application features:

1. Start the system.
2. Connect to the application container.
3. Add a new student.
4. List student records.
5. Update the student's department.
6. List records to verify the update.
7. Try to add a student with a duplicate ID.
8. Verify that the duplicate record is rejected.
9. Delete the original student.
10. List records to verify the deletion.
11. Detach from the application.
12. Check the system status.
13. Stop the system.

## 16. Troubleshooting

### The Menu Is Not Visible

Press Enter after attaching to the application
container.

### The Application Is Not Running

Check the system status:

```bash
sudo ./scripts/status.sh
```

Restart the system if necessary:

```bash
sudo ./scripts/start.sh
```

### Database Connection Error

Inspect the PostgreSQL container logs:

```bash
sudo docker logs sis-postgres
```

Check the environment configuration without
sharing the database password.

### Student Record Cannot Be Added

Check that:

- The student ID contains only digits.
- Required fields are not empty.
- The email address is valid.
- The student ID is unique.
- The email address is unique.

## 17. Additional Documentation

- [Project Overview](README.md)
- [Installation Guide](INSTALL.md)
- [Project Wiki](https://github.com/Cerendfbu/student-information-system/wiki)
## Using Direct Commands

Users can perform student management operations without opening the interactive menu.

| Command | Description |
|---|---|
| `add` | Adds a new student. |
| `list` | Displays all student records. |
| `update` | Updates selected fields of an existing student. |
| `delete` | Deletes a student by ID. |
| `--help` | Displays available commands. |

To display the available options:

```bash
sudo docker exec sis-app ./sis --help
```

The update command requires a student ID and at least one field to change. Other student information remains unchanged.

The direct delete command removes the selected student without an additional confirmation prompt. The interactive menu still asks for confirmation.

Successful commands return exit code 0. Failed commands return exit code 1.

Application logs contain timestamps, successful operations and error messages.