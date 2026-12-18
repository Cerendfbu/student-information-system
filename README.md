# Student Information System with Docker Containers

![CI Status](https://github.com/Cerendfbu/student-information-system/actions/workflows/ci.yml/badge.svg)

## Project Overview

This project is a Student Information System developed
for the System Programming course at Fenerbahce University.

The application is written in C++ and uses PostgreSQL
for database management. Docker containers provide an
isolated environment for the application and database.

Bash scripts are used to manage the Docker resources
and simplify system operations.

## Student Information

- Student: Ceren Duvarci
- Student ID: 230304014
- Department: Computer Engineering
- Course: System Programming
- Project Type: Individual Project

## Features

- Add new student records
- List existing students
- Update student information
- Delete student records
- Input validation
- Duplicate record handling
- Database transaction management
- Exception handling
- Persistent error logging
- Automated unit and integration tests
- Docker-based application deployment
- Automated CI with GitHub Actions

## Technologies

| Technology | Purpose |
|------------|---------|
| C++17 | Application development |
| PostgreSQL | Database management |
| libpqxx | C++ database connection |
| Docker | Containerization |
| Ubuntu 24.04 | Application container environment |
| Bash | Docker orchestration |
| Makefile | Build and test automation |
| Git and GitHub | Version control |
| GitHub Actions | Continuous integration |
| ShellCheck | Bash script validation |

## System Architecture

The system consists of two Docker containers connected
through a private bridge network.

```mermaid
flowchart TD
    U[User] --> A[C++ Application]
    B[Bash Scripts] --> A
    B --> P[PostgreSQL Container]
    A --> N[Private Docker Network]
    N --> P
    P --> V[Persistent Database Volume]
    A --> L[Persistent Log Directory]
```

### Docker Resources

| Resource | Name |
|----------|------|
| Application container | sis-app |
| Database container | sis-postgres |
| Docker network | sis-network |
| Database volume | sis-db-data |
| Local application image | sis-project-app:dev |

Docker Compose is not used in this project.
All Docker resources are managed through Bash scripts.

## Prerequisites

- Git
- Docker Engine
- Bash
- Internet connection for the initial Docker build

C++ and PostgreSQL dependencies are installed inside
the Docker containers.

## Quick Start

Clone the repository:

```bash
git clone https://github.com/Cerendfbu/student-information-system.git
cd student-information-system
```

Create the environment configuration:

```bash
cp .env.example .env
chmod 600 .env
```

Edit the `.env` file and replace the example password
with a secure password before starting the system.

Start the system:

```bash
sudo ./scripts/start.sh
```

Open the student management menu:

```bash
sudo docker attach sis-app
```

Press Enter if the menu is not visible.

To detach from the container without stopping the
application, press Ctrl+P followed by Ctrl+Q.

## Application Menu

```text
Student Information System

1. Add Student
2. List Students
3. Update Student
4. Delete Student
0. Exit
```

Each student record contains:

- Student ID
- First name
- Last name
- Department
- Email address

## Bash Scripts

| Script | Description |
|--------|-------------|
| start.sh | Starts the database and application containers |
| stop.sh | Stops and removes containers while preserving data |
| status.sh | Displays the status of Docker resources |
| reset.sh | Removes containers, network and database volume |
| push.sh | Builds and publishes application images to Docker Hub |

Check the system status:

```bash
sudo ./scripts/status.sh
```

Stop the system:

```bash
sudo ./scripts/stop.sh
```

Reset the system:

```bash
sudo ./scripts/reset.sh
```

**Warning:** The reset script permanently deletes
all student records stored in the database volume.

## Database Management

Student records are stored in a PostgreSQL database.

The database schema is automatically initialized when
the application starts.

The application uses parameterized SQL queries to
handle database operations safely.

Transactions are used for database operations.
Successful transactions are committed, while failed
operations are rolled back.

## Data Persistence

PostgreSQL data is stored in a named Docker volume
called `sis-db-data`.

Student records remain available after stopping and
restarting the system.

The volume is removed only when the reset script
or another explicit volume removal command is used.

## Error Logging

Application errors are recorded with timestamps.

The log directory is mounted from the host system
into the application container.

Log file location:

```text
logs/sis.log
```

View the log file:

```bash
sudo cat logs/sis.log
```

Log records are preserved when the application
container is removed or recreated.

## Automated Testing

The project includes 18 automated tests.

| Test Type | Number of Tests |
|-----------|-----------------|
| Unit tests | 8 |
| Integration tests | 10 |
| Total | 18 |

Unit tests check student input validation.

Integration tests check database initialization,
CRUD operations, duplicate records and failed
transaction handling.

Integration tests use a separate PostgreSQL test
database to protect existing student records.

Available Makefile commands:

```bash
make
make unit-test
make integration-test
make test
make clean
```

The integration-test and test commands require
the isolated PostgreSQL test environment.

See INSTALL.md for the complete Docker-based
testing instructions.

## Continuous Integration

GitHub Actions automatically checks the project
when changes are pushed or pull requests are created
for the configured branches.

The CI workflow performs:

- Bash script validation with ShellCheck
- Docker image build
- PostgreSQL test environment setup
- Unit and integration tests
- Test resource cleanup

[View GitHub Actions](https://github.com/Cerendfbu/student-information-system/actions)

## Docker Hub

The application image is available on Docker Hub:

https://hub.docker.com/r/cerendfbu/sis-project-app

The final release is planned to use the following tags:

- v1.0
- latest

## Project Structure

```text
student-information-system/
├── .github/
│   └── workflows/
│       └── ci.yml
├── database/
│   ├── README.md
│   └── schema.sql
├── include/
│   ├── Database.h
│   ├── Student.h
│   └── Validation.h
├── src/
│   ├── Database.cpp
│   ├── Validation.cpp
│   └── main.cpp
├── scripts/
│   ├── start.sh
│   ├── stop.sh
│   ├── status.sh
│   ├── reset.sh
│   └── push.sh
├── tests/
│   ├── crud_test.cpp
│   └── validation_test.cpp
├── .dockerignore
├── .env.example
├── .gitignore
├── Dockerfile
├── INSTALL.md
├── LICENSE
├── MANUAL.md
├── Makefile
└── README.md
```

## Development Workflow

The project uses a branch-based development workflow.

- main: Final project versions
- develop: Integrated development changes
- feature/*: Individual development tasks

Changes are reviewed through pull requests before
being merged.

GitHub Issues, Milestones, Project Board and Wiki
are used to organize and document project progress.

## Documentation

- [Installation Guide](INSTALL.md)
- [User Manual](MANUAL.md)
- [Project Wiki](https://github.com/Cerendfbu/student-information-system/wiki)

## Technical References

- Docker Documentation: https://docs.docker.com/
- PostgreSQL Documentation: https://www.postgresql.org/docs/
- libpqxx: https://github.com/jtv/libpqxx
- GNU Bash Manual: https://www.gnu.org/software/bash/manual/
- GNU Make Manual: https://www.gnu.org/software/make/manual/
- Git Documentation: https://git-scm.com/doc
- GitHub Actions Documentation: https://docs.github.com/en/actions
- ShellCheck: https://www.shellcheck.net/

## License

See the LICENSE file for license information.

## Command-Line Usage

The application supports both an interactive menu and direct command-line operations.

Start the system before running these commands.

```bash
sudo ./scripts/start.sh
```

Example commands:

```bash
sudo docker exec sis-app ./sis add --id 9999 --name Alice --surname Smith --dept "Computer Engineering" --email alice@example.com

sudo docker exec sis-app ./sis list

sudo docker exec sis-app ./sis update --id 9999 --email alice.updated@example.com

sudo docker exec sis-app ./sis delete --id 9999
```

The interactive menu is still available through `docker attach`.

Successful operations and errors are recorded in `logs/sis.log`.