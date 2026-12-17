# Week 3 Progress

## Done
- CRUD commands with libpqxx: `sis add`, `sis list`, `sis update`, `sis delete` (#19, PR #17)
- Every write runs in a `pqxx::work` transaction; on a duplicate id/e-mail or a missing id the
  transaction is aborted (rollback) and a clear message is shown
- Parameterised queries (`exec_params`, `$1..$5`) so user input never goes into the SQL text
- Input validation: id (digits, 1–9, > 0), name/surname (letters incl. Turkish, `-`, `'`),
  department, e-mail (regex); unknown or repeated options are rejected
- Logging: every operation and error with timestamp to `sis.log`, kept in the `sis-logs` volume
- Exit codes: 0 ok, 1 input error, 2 database error
- `./sis` wrapper runs one command in a `--rm` container on `sis-network`
- Fixes in `start.sh`: `pg_isready -h 127.0.0.1` (TCP) and PostgreSQL 18 volume path (#20, PR #18)
- `reset.sh`: removes containers, network and both volumes; asks first, `-y`, `--images` (#21, PR #22)
- Tests with GoogleTest + CTest (#24, PR #26): 13 validation unit tests, 2 DB-config unit tests,
  9 integration tests on a real PostgreSQL (incl. rollback), 2 CLI tests
- GitHub Actions CI (#25, PR #27): shellcheck + no-compose rule, build + all tests against a
  PostgreSQL service container, Docker image build + smoke test
- Final INSTALL.md and MANUAL.md, README updated, version 1.0.0, demo script and Q&A notes
- End-to-end test `tests/e2e.sh` and a fourth CI job that runs it with real containers
- Presentation slides (`docs/presentation/SIS_Presentation.pptx` + PDF)
- Release `v1.0`

## Decisions
- `update` uses `COALESCE($n, column)` so only the given fields change, in one SQL statement
- `list` uses a `read_transaction` (read-only, no commit needed)
- Integration tests are skipped when `TEST_DB_NAME` is not set, so a normal build never
  empties a real database; CI fails if any test is skipped
- Input is validated before a DB connection is opened

## Problems and solutions
- `pg_isready` said "ready" during the first-start init server → check over TCP with `-h 127.0.0.1`
- PostgreSQL 18 image stores data under `/var/lib/postgresql/<version>` → volume mounted on
  `/var/lib/postgresql`
- `std::setw` counts bytes, Turkish letters broke the `list` table → own `pad()` counting UTF-8 characters

## Still to do
- Push the final `v1.0` image to Docker Hub and put the real link in README (#8)
