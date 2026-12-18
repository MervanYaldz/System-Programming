# Student Information System (SIS) with Docker

[![CI](https://github.com/MervanYaldz/System-Programming/actions/workflows/ci.yml/badge.svg)](https://github.com/MervanYaldz/System-Programming/actions/workflows/ci.yml)

System Programming term project. A C++ command-line Student Information System
that runs in Docker containers and stores data in PostgreSQL.
Containers are managed with **Bash scripts** (no Docker Compose).

> **Status:** [v1.0](https://github.com/MervanYaldz/System-Programming/releases/tag/v1.0) – complete. CRUD commands with transactions, Bash orchestration,
> tests, CI and Docker Hub image are done.

| Document | Content |
|----------|---------|
| [INSTALL.md](INSTALL.md) | installation, `.env` settings, troubleshooting |
| [MANUAL.md](MANUAL.md) | all commands, field rules, error messages, logs |
| [docs/presentation/](docs/presentation/) | demo script and Q&A preparation |
| [docs/wiki/](docs/wiki/) | weekly progress notes (also in the GitHub Wiki) |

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
├── sis             # wrapper: runs one app command in a container
├── scripts/        # start.sh, stop.sh, status.sh, reset.sh, push.sh, common.sh
├── tests/          # GoogleTest unit + integration tests
├── .github/        # CI workflow and PR template
└── docs/           # wiki notes and presentation material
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

Use the application:

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
```

`./sis` starts a short-lived container (`--rm`) on `sis-network` for each command.
See [MANUAL.md](MANUAL.md) for every command and error message.

## Features

- Add, list, update and delete students (ID, name, surname, department, e-mail)
- PostgreSQL access with **libpqxx**, every write in a transaction (commit / rollback)
- Parameterised queries (`$1, $2 …`), so no SQL injection
- Input validation with clear messages; unique id and e-mail
- Logging of every operation and error to `sis.log` (kept in the `sis-logs` volume)
- Exit codes: `0` ok, `1` input error, `2` database error

## Scripts

| Script | What it does |
|--------|--------------|
| `start.sh` | Creates network and volume (if missing), starts PostgreSQL, waits with `pg_isready`, builds the app image, runs the app container. Can be run many times. |
| `stop.sh` | Removes containers and network. Keeps the volume. |
| `status.sh` | Shows containers, network, volume, DB readiness and image. |
| `push.sh` | Pushes the image to Docker Hub (`v1.0` and `latest`). |
| `reset.sh` | Removes containers, network and both volumes (all data!). Asks first in a terminal; `-y` skips the question, `--images` also removes the local image. |

All scripts use `set -euo pipefail`, `trap`, and are checked with `shellcheck`.

## Tests

Tests use **GoogleTest** and **CTest** (`sudo apt install libgtest-dev libpqxx-dev cmake`).

| File | Type | What it checks |
|------|------|----------------|
| `tests/test_validation.cpp` | unit | option parsing, id, name, department, email validation |
| `tests/test_db_config.cpp` | unit | connection string from `DB_*` environment variables |
| `tests/test_repository.cpp` | integration | add, list, update, delete on a real PostgreSQL, duplicate id/email, rollback |
| `CMakeLists.txt` (`cli_*`) | CLI | `sis version`, unknown command exit code |
| `tests/e2e.sh` | end-to-end | `start.sh` twice, full CRUD with `./sis`, errors/rollback, data kept after `stop.sh` + `start.sh`, `status.sh`, `reset.sh` |

```bash
cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure          # integration tests are skipped

# With a test database (its "students" table is emptied by the tests!):
TEST_DB_NAME=sisdb_test DB_HOST=localhost DB_USER=sisuser DB_PASSWORD=secret \
    ctest --test-dir build --output-on-failure

# End-to-end with real containers (deletes local SIS data: it runs reset.sh)
./tests/e2e.sh
```

CI (`.github/workflows/ci.yml`) runs four jobs on every PR: shellcheck + no-compose rule,
build + all tests against PostgreSQL, Docker image build + smoke test, and `tests/e2e.sh`.

## Presentation

- Slides: [`docs/presentation/SIS_Presentation.pptx`](docs/presentation/SIS_Presentation.pptx) (PDF: [`SIS_Presentation.pdf`](docs/presentation/SIS_Presentation.pdf))
- Demo script: [`docs/presentation/DEMO_SCRIPT.md`](docs/presentation/DEMO_SCRIPT.md)
- Q&A preparation: [`docs/presentation/QA.md`](docs/presentation/QA.md)

## Docker Hub

Image: **[mervanyaldz/sis-project-app](https://hub.docker.com/r/mervanyaldz/sis-project-app)** (public)

Tags: `v1.0`, `latest`

```bash
docker pull mervanyaldz/sis-project-app:v1.0
```

## Roadmap

- [x] Week 1 – Repository, branches, project board, skeleton scripts
- [x] Week 2 – Dockerfile, PostgreSQL container, network, volume, start/stop/status, first push
- [x] Week 3 – CRUD with libpqxx, transactions, logging, tests, CI, final docs, v1.0

## License

MIT – see [LICENSE](LICENSE).
