#!/usr/bin/env bash
# status.sh - shows the status of containers, network, volume and image.

set -euo pipefail

# shellcheck source=scripts/common.sh
source "$(dirname "$0")/common.sh"

trap 'err "status.sh failed on line $LINENO"' ERR

load_env
check_docker

echo "========== Containers =========="
for c in "$DB_CONTAINER" "$APP_CONTAINER"; do
    if container_exists "$c"; then
        state="$(docker container inspect -f '{{.State.Status}}' "$c")"
        printf "  %-12s %s\n" "$c" "$state"
    else
        printf "  %-12s %s\n" "$c" "not created"
    fi
done

echo "========== Network ============="
if network_exists "$NETWORK_NAME"; then
    echo "  $NETWORK_NAME: exists"
    members="$(docker network inspect -f '{{range .Containers}}{{.Name}} {{end}}' "$NETWORK_NAME")"
    echo "  connected: ${members:-none}"
else
    echo "  $NETWORK_NAME: not created"
fi

echo "========== Volumes ============="
for v in "$VOLUME_NAME" "$LOG_VOLUME_NAME"; do
    if volume_exists "$v"; then
        echo "  $v: exists"
    else
        echo "  $v: not created"
    fi
done

echo "========== Database ============"
if container_running "$DB_CONTAINER" && \
   docker exec "$DB_CONTAINER" pg_isready -h 127.0.0.1 -U "$DB_USER" -d "$DB_NAME" >/dev/null 2>&1; then
    echo "  PostgreSQL: ready"
else
    echo "  PostgreSQL: not ready"
fi

echo "========== Image ==============="
docker image ls "$APP_IMAGE" --format '  {{.Repository}}:{{.Tag}}  {{.Size}}' || true
