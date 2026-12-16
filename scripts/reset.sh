#!/bin/bash

set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

VOLUME="sis-db-data"

trap 'echo "Error: System reset failed." >&2' ERR

echo "Resetting Student Information System..."
echo "Warning: All stored student records will be deleted."

# Check Docker availability
docker info >/dev/null

# Stop containers and remove the network
./scripts/stop.sh

# Remove the database volume
if docker volume inspect "$VOLUME" >/dev/null 2>&1; then
    docker volume rm "$VOLUME"
    echo "Database volume removed."
else
    echo "Database volume does not exist."
fi

echo "System reset completed."