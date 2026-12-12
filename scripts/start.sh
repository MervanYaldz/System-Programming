#!/usr/bin/env bash
# start.sh - creates network + volume, starts PostgreSQL and waits for it.
# TODO: build and run the C++ app container.
# Safe to run more than once (idempotent).

set -euo pipefail

# shellcheck source=scripts/common.sh
source "$(dirname "$0")/common.sh"

STARTED_OK=false
on_exit() {
    local code=$?
    if [[ "$STARTED_OK" != "true" ]]; then
        err "start.sh failed (exit code $code). Run ./scripts/status.sh or 'docker logs ${DB_CONTAINER:-sis-db}' to check."
    fi
}
trap on_exit EXIT

load_env
check_docker

# 1) Network
if network_exists "$NETWORK_NAME"; then
    log "Network '$NETWORK_NAME' already exists"
else
    log "Creating network '$NETWORK_NAME'"
    docker network create --driver bridge "$NETWORK_NAME" >/dev/null
fi

# 2) Volume
if volume_exists "$VOLUME_NAME"; then
    log "Volume '$VOLUME_NAME' already exists"
else
    log "Creating volume '$VOLUME_NAME'"
    docker volume create "$VOLUME_NAME" >/dev/null
fi

# TODO: start PostgreSQL container

STARTED_OK=true
log "Network and volume are ready."
