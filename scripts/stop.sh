#!/bin/bash
set -euo pipefail

NETWORK="sis-network"
DB_CONTAINER="sis-postgres"
APP_CONTAINER="sis-app"

trap 'echo "An error occurred while stopping the system."' ERR

echo "Stopping Student Information System..."

# Stop and remove the application container
if docker container inspect "$APP_CONTAINER" >/dev/null 2>&1; then
    docker stop "$APP_CONTAINER"
    docker rm "$APP_CONTAINER"
fi

# Stop and remove the PostgreSQL container
if docker container inspect "$DB_CONTAINER" >/dev/null 2>&1; then
    docker stop "$DB_CONTAINER"
    docker rm "$DB_CONTAINER"
fi

# Remove the Docker network
if docker network inspect "$NETWORK" >/dev/null 2>&1; then
    docker network rm "$NETWORK"
fi

# Keep the database volume
echo "Database volume is preserved."

echo "System stopped successfully."