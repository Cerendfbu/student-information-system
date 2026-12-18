#!/bin/bash
set -euo pipefail

trap 'echo "An error occurred while checking system status."' ERR

echo "Student Information System - Status"
echo "-----------------------------------"

# Check Docker availability
docker info >/dev/null

# Display container status
echo ""
echo "Containers:"
docker ps -a \
    --filter "name=^/sis-postgres$" \
    --filter "name=^/sis-app$" \
    --format "table {{.Names}}\t{{.Status}}\t{{.Image}}"

# Display network status
echo ""
echo "Network:"
if docker network inspect sis-network >/dev/null 2>&1; then
    echo "sis-network: Available"
else
    echo "sis-network: Not found"
fi

# Display volume status
echo ""
echo "Volume:"
if docker volume inspect sis-db-data >/dev/null 2>&1; then
    echo "sis-db-data: Available"
else
    echo "sis-db-data: Not found"
fi