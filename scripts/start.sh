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

# Check environment configuration
if [[ ! -f .env ]]; then
    echo "Error: .env file not found."
    echo "Create it using .env.example."
    exit 1
fi

# Create the network if it does not exist
if ! docker network inspect "$NETWORK" >/dev/null 2>&1; then
    docker network create --driver bridge "$NETWORK"
    NETWORK_CREATED=true
fi

# Create the database volume if it does not exist
if ! docker volume inspect "$VOLUME" >/dev/null 2>&1; then
    docker volume create "$VOLUME"
fi

# Start PostgreSQL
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

# Wait until PostgreSQL accepts connections
echo "Waiting for PostgreSQL..."

for ((i=1; i<=30; i++)); do
    if docker exec "$DB_CONTAINER" sh -c \
        'pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB"' \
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

# Create the persistent log directory
mkdir -p logs

# Recreate the application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker rm -f "$APP_CONTAINER" >/dev/null
fi

APP_CREATED=true

# Start the application with interactive terminal support
docker run -dit \
    --name "$APP_CONTAINER" \
    --network "$NETWORK" \
    --env-file .env \
    -v "$PWD/logs:/app/logs" \
    "$APP_IMAGE"

# Verify that the application is running
sleep 2

if [[ "$(docker inspect -f '{{.State.Running}}' "$APP_CONTAINER")" != "true" ]]; then
    echo "Error: Application container failed to start."
    docker logs "$APP_CONTAINER" >&2
    exit 1
fi

echo "System startup completed."
echo ""
echo "Open the student management menu:"
echo "  docker attach $APP_CONTAINER"
echo ""
echo "Use Ctrl+P followed by Ctrl+Q to detach."