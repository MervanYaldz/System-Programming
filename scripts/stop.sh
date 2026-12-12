#!/usr/bin/env bash
# stop.sh - stops and removes the containers and the network.
# The volume is NOT removed, so the database data is kept (use reset.sh for that).

set -euo pipefail

# shellcheck source=scripts/common.sh
source "$(dirname "$0")/common.sh"

trap 'err "stop.sh failed on line $LINENO"' ERR

load_env
check_docker

for c in "$APP_CONTAINER" "$DB_CONTAINER"; do
    if container_exists "$c"; then
        log "Stopping and removing container '$c'"
        docker rm -f "$c" >/dev/null
    else
        log "Container '$c' does not exist, skipping"
    fi
done

if network_exists "$NETWORK_NAME"; then
    log "Removing network '$NETWORK_NAME'"
    docker network rm "$NETWORK_NAME" >/dev/null
else
    log "Network '$NETWORK_NAME' does not exist, skipping"
fi

log "Stopped. Volume '$VOLUME_NAME' is kept (data is safe)."
