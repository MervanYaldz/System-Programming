# Bash Scripts

| Script | Does | Idempotent because |
|--------|------|--------------------|
| `start.sh` | network, volumes, PostgreSQL, `pg_isready` wait, build image, run app | checks each resource before creating it; old app container is replaced |
| `stop.sh` | removes containers and network, keeps volumes | skips anything that does not exist |
| `reset.sh` | removes containers, network, both volumes (`-y`, `--images`) | skips anything that does not exist |
| `status.sh` | shows containers, network members, volumes, DB readiness, image | read only |
| `push.sh` | pushes `IMAGE_TAG` and `latest` to Docker Hub | `docker push` of an existing tag is a no-op |
| `sis` | runs one app command in a `--rm` container | — |

Shared rules (all in `scripts/common.sh` or at the top of each script):
- `set -euo pipefail` and a `trap` that prints where it failed
- variables from `.env` (falls back to `.env.example` with a warning)
- `shellcheck scripts/*.sh sis tests/e2e.sh` is clean and checked in CI

## Why `pg_isready -h 127.0.0.1`?
On the first start the postgres image runs a temporary init server on the unix socket only.
Without `-h`, `pg_isready` reported "ready" too early; over TCP it waits for the real server.
