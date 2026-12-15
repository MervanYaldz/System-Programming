#!/usr/bin/env bash
# reset.sh - removes EVERYTHING the project created:
#   containers (app + db), network, database volume and log volume.
# All student records are deleted! Use stop.sh if you want to keep the data.
#
# Usage:
#   ./scripts/reset.sh            asks for confirmation (when run in a terminal)
#   ./scripts/reset.sh -y         no question
#   ./scripts/reset.sh --images   also removes the local application image
# Safe to run more than once (idempotent).

set -euo pipefail

# shellcheck source=scripts/common.sh
source "$(dirname "$0")/common.sh"

trap 'err "reset.sh failed on line $LINENO"' ERR

usage() {
    echo "Usage: $0 [-y|--yes] [--images] [-h|--help]"
}

ASSUME_YES=false
REMOVE_IMAGES=false
for arg in "$@"; do
    case "$arg" in
        -y|--yes)  ASSUME_YES=true ;;
        --images)  REMOVE_IMAGES=true ;;
        -h|--help) usage; exit 0 ;;
        *)         err "unknown option: $arg"; usage; exit 1 ;;
    esac
done

load_env
check_docker

# Ask only when a person is at the terminal; scripts and CI run without a question
if [[ "$ASSUME_YES" != "true" && -t 0 ]]; then
    warn "This deletes containers, network and volumes '$VOLUME_NAME' and '$LOG_VOLUME_NAME'."
    warn "ALL student data will be lost."
    read -r -p "Continue? [y/N] " answer
    if [[ ! "$answer" =~ ^[Yy]([Ee][Ss])?$ ]]; then
        log "Cancelled, nothing was removed."
        exit 0
    fi
fi

# 1) Containers (app first, it depends on the database)
for c in "$APP_CONTAINER" "$DB_CONTAINER"; do
    if container_exists "$c"; then
        log "Removing container '$c'"
        docker rm -f "$c" >/dev/null
    else
        log "Container '$c' does not exist, skipping"
    fi
done

# 2) Network
if network_exists "$NETWORK_NAME"; then
    log "Removing network '$NETWORK_NAME'"
    docker network rm "$NETWORK_NAME" >/dev/null
else
    log "Network '$NETWORK_NAME' does not exist, skipping"
fi

# 3) Volumes (database data + logs)
for v in "$VOLUME_NAME" "$LOG_VOLUME_NAME"; do
    if volume_exists "$v"; then
        log "Removing volume '$v'"
        docker volume rm "$v" >/dev/null
    else
        log "Volume '$v' does not exist, skipping"
    fi
done

# 4) Local application image (only with --images)
if [[ "$REMOVE_IMAGES" == "true" ]]; then
    for tag in "$IMAGE_TAG" latest; do
        if docker image inspect "$APP_IMAGE:$tag" >/dev/null 2>&1; then
            log "Removing image '$APP_IMAGE:$tag'"
            docker image rm "$APP_IMAGE:$tag" >/dev/null
        fi
    done
fi

log "Reset complete. Run ./scripts/start.sh to start from a clean state."
