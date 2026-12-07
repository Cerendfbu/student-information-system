# PostgreSQL Configuration

## Docker Resources

- Image: postgres:latest
- Container name: sis-postgres
- Network: sis-network
- Volume: sis-db-data
- Volume path: /var/lib/postgresql
- Database name: sis_db
- Database user: sis_user
- Database port: 5432

## Environment Variables

The database configuration is stored in the .env file.
The .env.example file provides an example configuration.

The actual password is not included in the repository.

## Testing

The PostgreSQL container was started successfully.

The following checks were completed:

- Docker network connection
- Named volume connection
- Database readiness using pg_isready
- PostgreSQL version check
- Database name and user verification

All checks were successful.

The container setup will be automated using Bash scripts.