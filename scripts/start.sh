#!/bin/bash
set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

NETWORK="sis-network"
VOLUME="sis-db-data"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"
APP_IMAGE="sis-project-app:dev"

APP_CREATED=false
DB_CREATED=false
NETWORK_CREATED=false

# Clean up newly created resources if startup fails
cleanup() {
    local exit_code=$?

    if [[ "$exit_code" -ne 0 ]]; then
        echo "Startup failed. Cleaning up resources..." >&2

        if [[ "$APP_CREATED" == true ]]; then
            docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
        fi

        if [[ "$DB_CREATED" == true ]]; then
            docker rm -f "$DB_CONTAINER" >/dev/null 2>&1 || true
        fi

        if [[ "$NETWORK_CREATED" == true ]]; then
            docker network rm "$NETWORK" >/dev/null 2>&1 || true
        fi
    fi
}

trap cleanup EXIT

echo "Starting Student Information System..."

# Check Docker availability
docker info >/dev/null

# Check the environment file
if [[ ! -f .env ]]; then
    echo "Error: .env file not found."
    echo "Create it using .env.example."
    exit 1
fi

# Create the Docker network
if ! docker network inspect "$NETWORK" >/dev/null 2>&1; then
    docker network create --driver bridge "$NETWORK"
    NETWORK_CREATED=true
fi

# Create the database volume
if ! docker volume inspect "$VOLUME" >/dev/null 2>&1; then
    docker volume create "$VOLUME"
fi

# Start the PostgreSQL container
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker start "$DB_CONTAINER" >/dev/null
else
    DB_CREATED=true

    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK" \
        --env-file .env \
        -v "$VOLUME:/var/lib/postgresql" \
        postgres:latest
fi

# Wait for PostgreSQL
echo "Waiting for PostgreSQL..."

for ((i=1; i<=30; i++)); do
    if docker exec "$DB_CONTAINER" sh -c \
        'pg_isready -U "$POSTGRES_USER" -d "$POSTGRES_DB"' \
        >/dev/null 2>&1; then
        break
    fi

    if [[ "$i" -eq 30 ]]; then
        echo "Error: PostgreSQL is not ready."
        exit 1
    fi

    sleep 2
done

echo "PostgreSQL is ready."

# Build the application image
docker build -t "$APP_IMAGE" .

# Remove the previous application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER" >/dev/null
fi

# Start the application container
APP_CREATED=true

docker run -d \
    --name "$APP_CONTAINER" \
    --network "$NETWORK" \
    --env-file .env \
    "$APP_IMAGE"

echo "System startup completed."