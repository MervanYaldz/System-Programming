# Q&A Preparation

## Docker

**What is the difference between an image and a container?**
An image is a read-only template (layers). A container is a running instance of an image with its own writable layer, processes and network interface.

**Why a multi-stage Dockerfile?**
The build stage has the compiler, CMake and `libpqxx-dev`. The runtime stage copies only the `sis` binary and installs only the runtime library `libpqxx-7.8t64`, so the final image is much smaller and has fewer packages (smaller attack surface).

**Why does the container run as a non-root user?**
If the program is attacked, the attacker does not get root inside the container. It is a security best practice.

**How do the two containers talk to each other?**
Both are on the user-defined bridge network `sis-network`. Docker's embedded DNS resolves the container name `sis-db` to its IP, so the app uses `DB_HOST=sis-db`.

**Why is the database port not published (`-p`)?**
The database only needs to be reachable by the app container. Not publishing it means nothing outside Docker (host or internet) can connect to it.

**Bridge network vs default network?**
On the default `bridge` network there is no DNS by container name. A user-defined bridge gives name resolution and isolates our containers from others.

**What is a named volume? Why not a bind mount?**
A named volume is storage managed by Docker (`docker volume create`). Data stays when the container is removed. It does not depend on a host folder path or host file permissions, so it is portable.

**What happens to the data after `stop.sh`? After `reset.sh`?**
`stop.sh` removes containers and network but keeps the volumes, so the data survives. `reset.sh` also removes the volumes, so all data is deleted.

**Why not Docker Compose?**
It is a project rule. The scripts do the same job: network, volumes, start order, readiness check, environment variables.

## Bash scripts

**What does `set -euo pipefail` do?**
`-e` stop on the first failing command, `-u` error on an undefined variable, `-o pipefail` a pipeline fails if any command in it fails (not only the last).

**What is `trap` used for?**
`start.sh` uses `trap on_exit EXIT` to print a helpful message if the script did not finish. Other scripts use `trap ... ERR` to print the line number of the failing command.

**What does idempotent mean, and how did you make `start.sh` idempotent?**
Running it many times gives the same result without errors. Before creating something the script checks whether it exists (`docker network inspect`, `docker volume inspect`, `docker container inspect`); an existing stopped DB container is started instead of re-created; the old app container is removed before a new one is run.

**Why is `pg_isready` needed?**
`docker run -d` returns as soon as the container starts, but PostgreSQL needs a few seconds to initialise. Without waiting, the app would fail to connect. The script tries 30 times with 2 seconds between tries.

**Why `pg_isready -h 127.0.0.1`?**
On first start the postgres image runs a temporary server only on the Unix socket to run init scripts. Without `-h`, `pg_isready` could say "ready" for that temporary server. Checking over TCP waits for the real server.

**How are environment variables managed?**
`.env` (not in Git) is loaded by `load_env` in `common.sh` with `set -a; source .env`. `.env.example` is the committed template. Defaults are set with `: "${VAR:=default}"`.

**What is shellcheck?**
A static analysis tool for shell scripts. It finds quoting bugs, unused variables, etc. Our scripts are clean, and CI checks it.

## C++ and database

**How does the app connect to PostgreSQL?**
With libpqxx. `buildConnectionString()` reads `DB_HOST`, `DB_PORT`, `DB_NAME`, `DB_USER`, `DB_PASSWORD` from the environment and opens a `pqxx::connection`.

**Where are transactions used? What is a rollback?**
`add`, `update` and `delete` each run in a `pqxx::work`. If everything is OK, `commit()` saves the change. If there is an error (duplicate id/e-mail, id not found), `abort()` rolls back, so the database is never left half-changed. `list` uses a `read_transaction`.

**How do you prevent SQL injection?**
All values are sent as parameters with `exec_params` (`$1, $2 …`). The values are never pasted into the SQL text.

**How does update change only some fields?**
`SET name = COALESCE($2, name)`. If an option is not given, the parameter is NULL (empty `std::optional`) and the old value is kept.

**How are errors handled?**
Own exception classes: `ValidationError` for bad input, `RepositoryError` for record problems. libpqxx exceptions (`broken_connection`, `sql_error`) are caught in `main`. Each error is logged and returns an exit code: 1 input, 2 database.

**Which C++ standard and features?**
C++17: `std::optional` (update fields), `std::regex` (e-mail), range-based for, `auto`, RAII (connection and transaction close automatically).

**What does the logger do?**
Writes `timestamp [LEVEL] message` to the file in `LOG_FILE` (`/home/sisapp/logs/sis.log` in the container, on the `sis-logs` volume). Errors are also printed to stderr.

## Tests and CI

**Which tests do you have?**
GoogleTest with CTest: 13 validation unit tests, 2 DB-config unit tests, 9 integration tests against a real PostgreSQL (add, list, duplicate id/e-mail with rollback, partial update, delete, unknown id), and 2 CLI tests (`sis version`, unknown command exit code).

**Unit test vs integration test?**
A unit test checks one function alone (e.g. `validateEmail`). An integration test checks parts working together, here the repository with a real database.

**What does the CI pipeline do?**
On every push and PR to `main`/`develop`: (1) shellcheck and "no docker-compose" check, (2) build and run all tests against a PostgreSQL service container, fail if any test is skipped, (3) build the Docker image and run `sis version` as a smoke test.

## Git and process

**What is your branch strategy?**
Git Flow-like: `feature/*` → PR → `develop` → PR → `main`. No direct pushes to `main` or `develop`. Every PR has a self-review checklist.

**How did you track the work?**
Three milestones (one per week), issues for every task, GitHub Projects board, weekly notes in the Wiki, release tag `v1.0`.
