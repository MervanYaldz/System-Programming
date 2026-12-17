# Architecture

```
 host: scripts/*.sh, ./sis
          │ docker CLI
 ┌────────┴──────────── sis-network (bridge) ─────────────────┐
 │  sis-app (C++ / libpqxx)  ── TCP 5432 ──▶  sis-db (postgres) │
 │     │                                         │             │
 │  volume sis-logs                         volume sis-pgdata   │
 └─────────────────────────────────────────────────────────────┘
```

- **sis-db** – official `postgres:latest`. No `-p` flag, so it is reachable only from
  containers on `sis-network`, by name (Docker DNS).
- **sis-app** – built from our multi-stage `Dockerfile` (Ubuntu 24.04, non-root user `sisapp`).
  `start.sh` runs it once with `sis ping`; `./sis` runs each command in a new `--rm` container.
- **Volumes** – `sis-pgdata` keeps the database between restarts; `sis-logs` keeps `sis.log`.

## C++ layers
| Layer | File | Job |
|-------|------|-----|
| CLI | `src/main.cpp` | parse options, run command, exit code 0/1/2 |
| Validation | `src/validation.cpp` | check id, names, dept, e-mail before any DB work |
| Repository | `src/student_repository.cpp` | SQL with `exec_params`, one transaction per write |
| DB | `src/db.cpp` | connection string from `DB_*` environment variables |
| Logging | `src/logger.cpp` | timestamped lines to stderr and `sis.log` |
