# Student Information System (SIS) with Docker

System Programming term project. A C++ command-line Student Information System
that runs in Docker containers and stores data in PostgreSQL.
Containers are managed with **Bash scripts** (no Docker Compose).

> **Status:** Week 2 – Docker containers and Bash orchestration are working.
> The CRUD commands will be added in Week 3.

## Architecture

```
            sis-network (private bridge network)
   +-------------------------------------------------+
   |                                                 |
   |   +--------------+   libpqxx    +------------+  |
   |   |   sis-app    | -----------> |   sis-db   |  |
   |   | (C++ CLI)    |   port 5432  | (postgres) |  |
   |   +--------------+              +-----+------+  |
   |                                       |         |
   +---------------------------------------|---------+
                                           v
                                  sis-pgdata (named volume)
```

| Part | Description |
|------|-------------|
| `sis-db` | Official `postgres:latest` image, data kept in volume `sis-pgdata` |
| `sis-app` | C++ app built from our own `Dockerfile` (multi-stage build) |
| `sis-network` | Bridge network, DB is **not** exposed to the host |

## Project structure

```
.
├── CMakeLists.txt
├── Dockerfile
├── .env.example
├── include/        # header files
├── src/            # C++ source files
├── scripts/        # start.sh, stop.sh, status.sh, push.sh, common.sh
└── docs/wiki/      # weekly progress notes (copied to GitHub Wiki)
```

## Quick start

Requirements: Ubuntu, Docker, Git.

```bash
git clone https://github.com/MervanYaldz/System-Programming.git
cd System-Programming
cp .env.example .env        # then edit the password and DOCKERHUB_USER
./scripts/start.sh          # network + volume + postgres + build + run
./scripts/status.sh         # see what is running
./scripts/stop.sh           # stop everything (data is kept)
```

Run any command of the app:

```bash
docker run --rm --network sis-network -e DB_HOST=sis-db --env-file .env \
    <dockerhub-user>/sis-project-app:latest ping
```

## Scripts

| Script | What it does |
|--------|--------------|
| `start.sh` | Creates network and volume (if missing), starts PostgreSQL, waits with `pg_isready`, builds the app image, runs the app container. Can be run many times. |
| `stop.sh` | Removes containers and network. Keeps the volume. |
| `status.sh` | Shows containers, network, volume, DB readiness and image. |
| `push.sh` | Pushes the image to Docker Hub (`v0.2` and `latest`). |
| `reset.sh` | Removes containers, network and both volumes (all data!). Asks first in a terminal; `-y` skips the question, `--images` also removes the local image. |

All scripts use `set -euo pipefail`, `trap`, and are checked with `shellcheck`.

## Docker Hub

Image: **https://hub.docker.com/r/<your-school-username>/sis-project-app**

```bash
docker pull <your-school-username>/sis-project-app:latest
```

## Roadmap

- [x] Week 1 – Repository, branches, project board, skeleton scripts
- [x] Week 2 – Dockerfile, PostgreSQL container, network, volume, start/stop/status, first push
- [ ] Week 3 – CRUD with libpqxx, transactions, logging, tests, CI, final docs

## License

MIT – see [LICENSE](LICENSE).
