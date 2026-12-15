#!/usr/bin/env bash
# start.sh - creates network + volume, starts PostgreSQL, waits for it,
# builds the C++ image and runs the app container on the same network.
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

# 2) Volumes (database data + application logs)
for v in "$VOLUME_NAME" "$LOG_VOLUME_NAME"; do
    if volume_exists "$v"; then
        log "Volume '$v' already exists"
    else
        log "Creating volume '$v'"
        docker volume create "$v" >/dev/null
    fi
done

# 3) PostgreSQL container
if container_running "$DB_CONTAINER"; then
    log "PostgreSQL container '$DB_CONTAINER' is already running"
elif container_exists "$DB_CONTAINER"; then
    log "Starting existing PostgreSQL container '$DB_CONTAINER'"
    docker start "$DB_CONTAINER" >/dev/null
else
    log "Running new PostgreSQL container '$DB_CONTAINER'"
    # No -p flag: the database is only reachable inside the private network
    docker run -d \
        --name "$DB_CONTAINER" \
        --network "$NETWORK_NAME" \
        -e POSTGRES_DB="$DB_NAME" \
        -e POSTGRES_USER="$DB_USER" \
        -e POSTGRES_PASSWORD="$DB_PASSWORD" \
        -v "$VOLUME_NAME":/var/lib/postgresql \
        postgres:latest >/dev/null
fi

# 4) Wait until PostgreSQL is ready (pg_isready)
log "Waiting for PostgreSQL to be ready..."
MAX_TRIES=30
for ((i = 1; i <= MAX_TRIES; i++)); do
    # -h 127.0.0.1 checks over TCP. Without it pg_isready uses the unix socket and can say
    # "ready" while the temporary init server is running (first start), before the real one is up.
    if docker exec "$DB_CONTAINER" pg_isready -h 127.0.0.1 -U "$DB_USER" -d "$DB_NAME" >/dev/null 2>&1; then
        log "PostgreSQL is ready (try $i)"
        break
    fi
    if (( i == MAX_TRIES )); then
        err "PostgreSQL did not become ready after $MAX_TRIES tries"
        exit 1
    fi
    sleep 2
done

# 5) Build the C++ application image
log "Building image '$APP_IMAGE:$IMAGE_TAG'"
docker build -t "$APP_IMAGE:$IMAGE_TAG" -t "$APP_IMAGE:latest" "$PROJECT_DIR"

# 6) Run the app container (remove old one first so the script can run twice)
if container_exists "$APP_CONTAINER"; then
    log "Removing old app container '$APP_CONTAINER'"
    docker rm -f "$APP_CONTAINER" >/dev/null
fi

log "Running app container '$APP_CONTAINER' (connection test)"
docker run --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    -e DB_HOST="$DB_CONTAINER" \
    -e DB_PORT=5432 \
    -e DB_NAME="$DB_NAME" \
    -e DB_USER="$DB_USER" \
    -e DB_PASSWORD="$DB_PASSWORD" \
    -v "$LOG_VOLUME_NAME":/home/sisapp/logs \
    "$APP_IMAGE:$IMAGE_TAG" ping

STARTED_OK=true
log "Everything is up. Try: ./sis list   (status: ./scripts/status.sh)"
