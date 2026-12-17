# Testing

| Level | Where | Count |
|-------|-------|-------|
| Unit – validation | `tests/test_validation.cpp` | 13 |
| Unit – DB config | `tests/test_db_config.cpp` | 2 |
| Integration – repository on real PostgreSQL | `tests/test_repository.cpp` | 9 |
| CLI smoke | `CMakeLists.txt` | 2 |
| End-to-end – scripts + containers | `tests/e2e.sh` | ~40 checks |

## Run
```bash
cmake -S . -B build && cmake --build build
TEST_DB_NAME=sisdb_test DB_HOST=localhost DB_USER=sisuser DB_PASSWORD=secret \
    ctest --test-dir build --output-on-failure
./tests/e2e.sh        # needs Docker; deletes local SIS data
```

Integration tests are skipped when `TEST_DB_NAME` is not set, so a normal build never
empties a real database. CI fails if any test is skipped.

## What e2e.sh checks
1. `reset.sh` and `start.sh` can each run twice without error
2. add / list / update / delete with `./sis`
3. duplicate id, bad id, bad e-mail, unknown option, missing id → error and nothing stored
4. `stop.sh` keeps the volume; data is still there after `start.sh`
5. `status.sh` shows PostgreSQL ready; `sis.log` has the operations
6. `reset.sh` removes containers, network and volumes
