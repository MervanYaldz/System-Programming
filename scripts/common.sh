#!/usr/bin/env bash
# Shared helpers for all scripts. Do not run this file directly, "source" it.

# Folder of the project (one level above scripts/)
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
export PROJECT_DIR

log()  { echo "[INFO]  $*"; }
warn() { echo "[WARN]  $*" >&2; }
err()  { echo "[ERROR] $*" >&2; }

# Load variables from .env (falls back to .env.example)
load_env() {
    local env_file="$PROJECT_DIR/.env"
    if [[ ! -f "$env_file" ]]; then
        warn ".env not found, using .env.example (copy it to .env and change the password!)"
        env_file="$PROJECT_DIR/.env.example"
    fi
    set -a
    # shellcheck source=/dev/null
    source "$env_file"
    set +a

    # Default values in case something is missing in .env
    : "${DB_NAME:=sisdb}"
    : "${DB_USER:=sisuser}"
    : "${DB_PASSWORD:=change_me}"
    : "${DB_PORT:=5432}"
    : "${NETWORK_NAME:=sis-network}"
    : "${VOLUME_NAME:=sis-pgdata}"
    : "${LOG_VOLUME_NAME:=sis-logs}"
    : "${DB_CONTAINER:=sis-db}"
    : "${APP_CONTAINER:=sis-app}"
    : "${DOCKERHUB_USER:=your-school-username}"
    : "${IMAGE_NAME:=sis-project-app}"
    : "${IMAGE_TAG:=latest}"
    APP_IMAGE="${DOCKERHUB_USER}/${IMAGE_NAME}"
    export APP_IMAGE
}

# Make sure docker is installed and the daemon is running
check_docker() {
    if ! command -v docker >/dev/null 2>&1; then
        err "docker is not installed"
        exit 1
    fi
    if ! docker info >/dev/null 2>&1; then
        err "docker daemon is not running (or you need sudo / docker group)"
        exit 1
    fi
}

container_exists()  { docker container inspect "$1" >/dev/null 2>&1; }
container_running() { [[ "$(docker container inspect -f '{{.State.Running}}' "$1" 2>/dev/null)" == "true" ]]; }
network_exists()    { docker network inspect "$1" >/dev/null 2>&1; }
volume_exists()     { docker volume inspect "$1" >/dev/null 2>&1; }
