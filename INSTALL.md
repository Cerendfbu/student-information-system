# Installation Guide

## 1. System Requirements

The following tools are required:

- Linux environment with Bash support
- Git
- Docker Engine
- Internet connection
- Sufficient disk space for Docker images

The project was developed on Ubuntu 26.04 using
Oracle VirtualBox.

The application container uses Ubuntu 24.04.

C++ and PostgreSQL dependencies are installed inside
Docker containers. They do not need to be installed
separately on the host when using Docker.

## 2. Install Required Tools

On Ubuntu, Git and Docker can be installed using:

```bash
sudo apt update
sudo apt install -y git docker.io
```

Start and enable the Docker service:

```bash
sudo systemctl enable --now docker
```

Verify the installation:

```bash
git --version
sudo docker --version
sudo docker info
```

If Docker is already installed and running,
this installation step can be skipped.

## 3. Clone the Repository

```bash
git clone https://github.com/Cerendfbu/student-information-system.git
cd student-information-system
```

## 4. Configure Environment Variables

Create the environment configuration file:

```bash
cp .env.example .env
chmod 600 .env
```

Open the file:

```bash
nano .env
```

Example configuration:

```text
POSTGRES_DB=sis_db
POSTGRES_USER=sis_user
POSTGRES_PASSWORD=change_me

DB_HOST=sis-postgres
DB_PORT=5432
```

Replace the example password with a secure password.

Save the file and exit the editor.

The .env file contains sensitive configuration
and must not be committed to GitHub.

The database password should be configured before
the first startup. Changing it later does not
automatically update an existing PostgreSQL database.

## 5. Check Script Permissions

```bash
chmod +x scripts/*.sh
```

## 6. Start the System

```bash
sudo ./scripts/start.sh
```

The startup script automatically:

- Checks Docker availability.
- Creates a private bridge network.
- Creates a persistent database volume.
- Starts PostgreSQL.
- Waits for PostgreSQL to accept connections.
- Builds the C++ application image.
- Creates the persistent log directory.
- Starts the application container.

## 7. Verify the System

```bash
sudo ./scripts/status.sh
```

Expected resources:

| Resource | Expected Status |
|----------|-----------------|
| sis-app | Running |
| sis-postgres | Running |
| sis-network | Available |
| sis-db-data | Available |

## 8. Open the Application

```bash
sudo docker attach sis-app
```

Press Enter if the application menu is not visible.

To detach without stopping the application,
press Ctrl+P followed by Ctrl+Q.

## 9. Stop the System

```bash
sudo ./scripts/stop.sh
```

This command removes the application container,
database container and Docker network.

The database volume and log files are preserved.

## 10. Reset the System

```bash
sudo ./scripts/reset.sh
```

WARNING: This command permanently removes the
database volume and all stored student records.

Back up important data before running this command.

## 11. Run Automated Tests

The project contains 8 unit tests and
10 integration tests.

The integration tests must use a separate database.

### Build the Test Image

```bash
sudo docker build -t sis-project-app:dev .
```

### Create a Test Network

```bash
sudo docker network create sis-test-network
```

### Start the Test Database

```bash
sudo docker run -d \
  --name sis-test-postgres \
  --network sis-test-network \
  -e POSTGRES_DB=sis_test_db \
  -e POSTGRES_USER=sis_test_user \
  -e POSTGRES_PASSWORD=test_password \
  postgres:latest
```

The test password is only used in the temporary
test environment.

### Check Database Readiness

```bash
sudo docker exec sis-test-postgres \
  pg_isready -h 127.0.0.1 \
  -U sis_test_user -d sis_test_db
```

Continue when PostgreSQL accepts connections.

### Run All Tests

```bash
sudo docker run --rm \
  --network sis-test-network \
  -e DB_HOST=sis-test-postgres \
  -e DB_PORT=5432 \
  -e POSTGRES_DB=sis_test_db \
  -e POSTGRES_USER=sis_test_user \
  -e POSTGRES_PASSWORD=test_password \
  sis-project-app:dev make test
```

Expected results:

```text
Unit tests:
Total tests: 8
Passed: 8
Failed: 0

Integration tests:
Total tests: 10
Passed: 10
Failed: 0
```

### Clean Up Test Resources

```bash
sudo docker rm -fv sis-test-postgres
sudo docker network rm sis-test-network
```

These commands remove only the temporary
test resources.

## 12. ShellCheck Validation

Install ShellCheck on Ubuntu:

```bash
sudo apt install -y shellcheck
```

Check all Bash scripts:

```bash
shellcheck scripts/*.sh
```

No output means that ShellCheck found no issues.

## 13. Error Logs

Application errors are stored in:

```text
logs/sis.log
```

View the log file:

```bash
sudo cat logs/sis.log
```

Log files remain available after the application
container is removed or recreated.

## 14. Troubleshooting

### Docker Service Is Not Running

```bash
sudo systemctl start docker
```

### Permission Denied

Run Docker commands with sudo or configure
appropriate Docker permissions.

### Environment File Is Missing

Create the configuration file:

```bash
cp .env.example .env
chmod 600 .env
```

Configure the database password before startup.

### PostgreSQL Connection Error

Check the system status:

```bash
sudo ./scripts/status.sh
```

Inspect PostgreSQL logs:

```bash
sudo docker logs sis-postgres
```

Check the database configuration in .env.

### Application Menu Is Not Visible

Press Enter after attaching to the container.

### Application Container Is Stopped

Restart the system:

```bash
sudo ./scripts/start.sh
```

## 15. Additional Documentation

- [Project Overview](README.md)
- [User Manual](MANUAL.md)
- [Project Wiki](https://github.com/Cerendfbu/student-information-system/wiki)
- [Docker Hub](https://hub.docker.com/r/cerendfbu/sis-project-app)