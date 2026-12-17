#!/usr/bin/env bash
# e2e.sh - end-to-end test of the whole system with real containers.
# It does what the instructor checks by hand:
#   1) start.sh twice (idempotent)        2) full CRUD cycle with ./sis
#   3) error handling + rollback           4) data survives stop.sh + start.sh
#   5) status.sh                           6) reset.sh removes everything
#
# Usage:  ./tests/e2e.sh
# WARNING: it runs reset.sh at the start and at the end, so all local student data is deleted.

set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

# shellcheck source=scripts/common.sh
source "$ROOT/scripts/common.sh"
load_env >/dev/null 2>&1

PASSED=0
FAILED=0
OUT=""

cleanup() {
    log "Cleaning up"
    ./scripts/reset.sh -y >/dev/null 2>&1 || true
}
trap cleanup EXIT

pass() { echo "  PASS  $*"; PASSED=$((PASSED + 1)); }
fail() {
    echo "  FAIL  $*"
    FAILED=$((FAILED + 1))
    # On GitHub Actions also write an annotation (visible on the PR without opening the log)
    if [[ -n "${GITHUB_ACTIONS:-}" ]]; then
        local detail
        detail="$(tail -n 8 <<<"$OUT" | sed ':a;N;$!ba;s/%/%25/g;s/\n/%0A/g')"
        echo "::error title=e2e: $*::${detail:-no output}"
    fi
}

# run_ok "description" command...   -> command must exit 0
run_ok() {
    local desc="$1"; shift
    if OUT="$("$@" 2>&1)"; then pass "$desc"; else fail "$desc"; echo "$OUT"; fi
}

# run_fail "description" command... -> command must exit non-zero
run_fail() {
    local desc="$1"; shift
    if OUT="$("$@" 2>&1)"; then fail "$desc (expected an error)"; echo "$OUT"; else pass "$desc"; fi
}

# expect_out "description" "text" -> the last command output must contain text
expect_out() {
    if grep -qF -- "$2" <<<"$OUT"; then pass "$1"; else fail "$1 (missing '$2')"; echo "$OUT"; fi
}

# expect_no_out "description" "text" -> the last command output must NOT contain text
expect_no_out() {
    if grep -qF -- "$2" <<<"$OUT"; then fail "$1 (found '$2')"; echo "$OUT"; else pass "$1"; fi
}

echo "== 0. Clean state"
run_ok "reset.sh -y on a clean machine" ./scripts/reset.sh -y
run_ok "reset.sh -y a second time (idempotent)" ./scripts/reset.sh -y

echo "== 1. start.sh (twice)"
run_ok "start.sh first run" ./scripts/start.sh
expect_out "app container reached PostgreSQL over the network" "OK: connected to PostgreSQL"
run_ok "start.sh second run (idempotent)" ./scripts/start.sh
expect_out "second run finds the existing network" "already exists"
expect_out "second run finds the running database" "already running"

echo "== 2. CRUD cycle"
run_ok "list on an empty database" ./sis list
expect_out "empty list message" "No students found."
run_ok "add 1001" ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
run_ok "add 1002 (Turkish letters)" ./sis add --id 1002 --name Ayşe --surname Demir --dept EEE --email ayse@school.edu
run_ok "list" ./sis list
expect_out "list shows 1001" "ali@school.edu"
expect_out "list shows 1002" "Ayşe"
expect_out "list shows count" "2 student(s)."
run_ok "update 1001 email" ./sis update --id 1001 --email ali.yilmaz@school.edu
run_ok "list after update" ./sis list
expect_out "updated email is stored" "ali.yilmaz@school.edu"
expect_out "other fields are unchanged" "Yilmaz"
run_ok "delete 1002" ./sis delete --id 1002
run_ok "list after delete" ./sis list
expect_no_out "1002 is gone" "Ayşe"
expect_out "one student left" "1 student(s)."

echo "== 3. Validation, errors and rollback"
run_fail "duplicate id is rejected" ./sis add --id 1001 --name Veli --surname Kaya --dept CSE --email veli@school.edu
run_fail "non-numeric id is rejected" ./sis add --id 12a --name X --surname Y --dept CSE --email x@y.com
run_fail "bad email is rejected" ./sis add --id 1003 --name Can --surname Ak --dept CSE --email not-an-email
run_fail "unknown option is rejected" ./sis add --id 1003 --name Can --surname Ak --dept CSE --emial can@school.edu
run_fail "update of a missing id fails" ./sis update --id 9999 --dept SE
run_fail "delete of a missing id fails" ./sis delete --id 9999
run_ok "list after the failed commands" ./sis list
expect_no_out "rolled-back insert left nothing behind" "veli@school.edu"
expect_out "still exactly one student" "1 student(s)."

echo "== 4. Persistence (stop.sh + start.sh)"
run_ok "stop.sh" ./scripts/stop.sh
run_fail "./sis refuses to run while the database is stopped" ./sis list
run_ok "stop.sh a second time (idempotent)" ./scripts/stop.sh
if volume_exists "$VOLUME_NAME"; then pass "volume kept after stop.sh"; else fail "volume kept after stop.sh"; fi
run_ok "start.sh after stop" ./scripts/start.sh
run_ok "list after restart" ./sis list
expect_out "data survived the restart" "ali.yilmaz@school.edu"

echo "== 5. status.sh and logs"
run_ok "status.sh" ./scripts/status.sh
expect_out "status shows PostgreSQL ready" "PostgreSQL: ready"
run_ok "log file is written to the log volume" \
    docker run --rm --entrypoint cat -v "$LOG_VOLUME_NAME":/home/sisapp/logs "$APP_IMAGE:$IMAGE_TAG" /home/sisapp/logs/sis.log
expect_out "log has the add operation" "added student id=1001"

echo "== 6. reset.sh"
run_ok "reset.sh -y" ./scripts/reset.sh -y
if volume_exists "$VOLUME_NAME"; then fail "database volume removed"; else pass "database volume removed"; fi
if network_exists "$NETWORK_NAME"; then fail "network removed"; else pass "network removed"; fi
if container_exists "$DB_CONTAINER"; then fail "database container removed"; else pass "database container removed"; fi

echo
echo "E2E result: $PASSED passed, $FAILED failed"
[[ "$FAILED" -eq 0 ]]
