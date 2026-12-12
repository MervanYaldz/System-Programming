#!/usr/bin/env bash
# push.sh - pushes the application image to Docker Hub.
# Week 2: initial version (pushes IMAGE_TAG and latest).
# Before running: docker login  (with your school-email Docker Hub account)

set -euo pipefail

# shellcheck source=scripts/common.sh
source "$(dirname "$0")/common.sh"

trap 'err "push.sh failed on line $LINENO"' ERR

load_env
check_docker

if [[ "$DOCKERHUB_USER" == "your-school-username" ]]; then
    err "Set DOCKERHUB_USER in .env first"
    exit 1
fi

if ! docker image inspect "$APP_IMAGE:$IMAGE_TAG" >/dev/null 2>&1; then
    log "Image not found locally, building it"
    docker build -t "$APP_IMAGE:$IMAGE_TAG" -t "$APP_IMAGE:latest" "$PROJECT_DIR"
fi

log "Pushing $APP_IMAGE:$IMAGE_TAG"
docker push "$APP_IMAGE:$IMAGE_TAG"

log "Pushing $APP_IMAGE:latest"
docker tag "$APP_IMAGE:$IMAGE_TAG" "$APP_IMAGE:latest"
docker push "$APP_IMAGE:latest"

log "Done: https://hub.docker.com/r/$APP_IMAGE"
