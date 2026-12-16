#!/bin/bash

set -euo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.."

LOCAL_IMAGE="sis-project-app:dev"
HUB_IMAGE="cerendfbu/sis-project-app"
VERSION="v1.0"

trap 'echo "Error: Docker Hub push failed." >&2' ERR

echo "Preparing Docker image for Docker Hub..."

# Check Docker availability
docker info >/dev/null

# Build the application image
docker build -t "$LOCAL_IMAGE" .

# Create release tags
docker tag "$LOCAL_IMAGE" "$HUB_IMAGE:$VERSION"
docker tag "$LOCAL_IMAGE" "$HUB_IMAGE:latest"

# Push both tags to Docker Hub
docker push "$HUB_IMAGE:$VERSION"
docker push "$HUB_IMAGE:latest"

echo "Docker images pushed successfully."
echo "$HUB_IMAGE:$VERSION"
echo "$HUB_IMAGE:latest"