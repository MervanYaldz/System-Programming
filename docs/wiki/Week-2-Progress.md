# Week 2 Progress

## Done
- `start.sh` creates network `sis-network` and volume `sis-pgdata` only if they do not exist
- PostgreSQL runs from `postgres:latest`, data is stored in the named volume
- DB port is not published to the host; only containers on `sis-network` can reach it
- `start.sh` waits for the DB with `pg_isready` (30 tries, 2 s each)
- Multi-stage `Dockerfile`: build stage with `libpqxx-dev`, small runtime stage, non-root user
- `sis ping` command connects to the DB with libpqxx (proves container-to-container networking)
- `stop.sh` removes containers and network but keeps the volume
- `status.sh` shows containers, network, volume, DB readiness and image
- First version of `push.sh`
- All scripts use `set -euo pipefail` and `trap`, and pass `shellcheck -x`

## Decisions
- No `-p 5432:5432`: the database should not be reachable from outside
- App container is removed and re-created on every `start.sh`, so the script can run many times
- Without the `pg_isready` loop the app could try to connect before Postgres finished starting

## Still to do
- Push the first image to Docker Hub and add the link to README (#8)

## Next week
- CRUD commands with transactions, input validation, logging
- Unit + integration tests, GitHub Actions CI
- `reset.sh`, final INSTALL.md / MANUAL.md, tag v1.0
