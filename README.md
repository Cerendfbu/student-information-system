# Student Information System

## Project Overview

This project is a command-line Student Information System developed for the System Programming course at Fenerbahce University.

The application uses C++ and PostgreSQL and runs inside Docker containers managed by Bash scripts.

## Technologies

- Ubuntu Linux
- C++
- PostgreSQL
- libpqxx
- Docker
- Bash scripting
- Git and GitHub
- Makefile

## Planned Features

- Add student records
- List student records
- Update student information
- Delete student records
- Database connection and transaction management
- Input validation and error handling
- Logging
- Unit and integration testing

## System Architecture

The system will consist of two Docker containers:

- C++ application container
- PostgreSQL database container

The containers will communicate through a private Docker bridge network. Database persistence will be provided by a named Docker volume.

Container management will be performed using Bash scripts without Docker Compose.

## Project Status

Week 1: Project setup and planning.

The project is currently under development.

## Course Information

- University: Fenerbahce University
- Course: System Programming
- Project Type: Individual Term Project

## Docker Hub

The application image is publicly available on Docker Hub.

Repository: [cerendfbu/sis-project-app](https://hub.docker.com/r/cerendfbu/sis-project-app)

To download the image:

```bash
docker pull cerendfbu/sis-project-app:latest
```

The current version includes the C++ application
and PostgreSQL connection.
The final version will include CRUD operations and tests.