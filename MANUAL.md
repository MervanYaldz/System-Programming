# User Manual – Student Information System (sis)

`sis` is a command-line program that keeps student records in a PostgreSQL
database. Every command runs in a short-lived Docker container that joins the
private network `sis-network` and talks to the database container `sis-db`.

> Before using `sis`, start the system once with `./scripts/start.sh`
> (see [INSTALL.md](INSTALL.md)).

## Command summary

| Command | Description |
|---------|-------------|
| `./sis add --id <id> --name <name> --surname <surname> --dept <dept> --email <email>` | Add a new student |
| `./sis list` | List all students, ordered by id |
| `./sis update --id <id> [--name ..] [--surname ..] [--dept ..] [--email ..]` | Change one or more fields of a student |
| `./sis delete --id <id>` | Delete a student |
| `./sis ping` | Test the connection to PostgreSQL |
| `./sis version` | Show the program version |
| `./sis help` | Show the usage message |

Options are written as `--option value`. Each option may be given only once.
Values with spaces must be quoted: `--name "Ayşe Nur"`.

## Field rules

| Field | Option | Rule |
|-------|--------|------|
| ID | `--id` | only digits, 1 to 9 digits, greater than 0, unique |
| Name | `--name` | 1–50 characters; letters, spaces, `-` and `'` (Turkish letters allowed) |
| Surname | `--surname` | same as name |
| Department | `--dept` | 1–50 characters, any text (e.g. `CSE`, `Computer Engineering`) |
| E-mail | `--email` | valid address like `user@domain.com`, max 100 characters, unique |

## Commands in detail

### Add a student

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
```
```
Student 1001 added.
```

All five options are required. The insert runs in a transaction: if the id or
e-mail already exists, the transaction is rolled back and nothing is saved.

### List students

```bash
./sis list
```
```
ID        NAME            SURNAME         DEPT      EMAIL
--------------------------------------------------------------------------------
1001      Ali             Yilmaz          CSE       ali@school.edu
1002      Ayşe            Demir           EEE       ayse@school.edu
2 student(s).
```

If the table is empty: `No students found.`

### Update a student

Give the id and **at least one** field to change. Fields that are not given keep their old value.

```bash
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis update --id 1001 --dept SE --surname "Yılmaz"
```
```
Student 1001 updated.
```

### Delete a student

```bash
./sis delete --id 1001
```
```
Student 1001 deleted.
```

### Check the connection

```bash
./sis ping
```
```
OK: connected to PostgreSQL
```

## A full example session

```bash
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis add --id 1002 --name Ayşe --surname Demir --dept EEE --email ayse@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1002
./sis list
./scripts/stop.sh        # data is kept in the volume
./scripts/start.sh
./sis list               # student 1001 is still there
```

## Error messages

Errors are printed to the screen as `ERROR: ...` and written to the log file.

| Situation | Message | Exit code |
|-----------|---------|-----------|
| Unknown command | `Unknown command: xyz` + usage | 1 |
| Missing option | `ERROR: add: missing required option --email` | 1 |
| Unknown / misspelled option | `ERROR: add: unknown option --emial` | 1 |
| Option without value | `ERROR: add: option --name needs a value` | 1 |
| Bad id | `ERROR: add: id must contain only digits, got '12a'` | 1 |
| Bad e-mail | `ERROR: add: invalid email address: 'ali@'` | 1 |
| Bad name | `ERROR: add: name can only contain letters, spaces, hyphens and apostrophes` | 1 |
| Id already exists | `ERROR: add: a student with id 1001 already exists` | 1 |
| E-mail already used | `ERROR: add: a student with this email already exists` | 1 |
| Id not found | `ERROR: update: no student with id 9999` | 1 |
| Nothing to update | `ERROR: update: nothing to update: give at least one of --name, --surname, --dept, --email` | 1 |
| Database not reachable | `ERROR: cannot connect to the database: ... (is it running? check ./scripts/status.sh)` | 2 |
| DB container not running | `[ERROR] database container 'sis-db' is not running. Run ./scripts/start.sh first.` | 1 |

Exit codes: `0` success, `1` wrong input or record problem, `2` database problem.
This makes `sis` easy to use in scripts: `./sis delete --id 5 || echo "failed"`.

## Logs

Every operation and every error is written with a timestamp to
`/home/sisapp/logs/sis.log` inside the container. That folder is the named volume
`sis-logs`, so the log is kept between runs.

```
2026-12-16 21:05:12 [INFO] added student id=1001
2026-12-16 21:05:20 [ERROR] add: a student with id 1001 already exists
```

Read the log:

```bash
docker run --rm -v sis-logs:/logs ubuntu:24.04 cat /logs/sis.log
```

## Managing the system

| Script | What it does |
|--------|--------------|
| `./scripts/start.sh` | create network and volumes, start PostgreSQL, wait with `pg_isready`, build and run the app (safe to run again) |
| `./scripts/status.sh` | show containers, network, volumes, DB readiness and image |
| `./scripts/stop.sh` | remove containers and network, **keep data** |
| `./scripts/reset.sh` | remove containers, network and volumes, **all data is deleted** (`-y` no question, `--images` also removes the image) |
| `./scripts/push.sh` | push the image to Docker Hub (`v1.0` and `latest`) |

## Database table

```sql
CREATE TABLE students (
    id         INTEGER PRIMARY KEY CHECK (id > 0),
    name       VARCHAR(50)  NOT NULL,
    surname    VARCHAR(50)  NOT NULL,
    department VARCHAR(50)  NOT NULL,
    email      VARCHAR(100) NOT NULL UNIQUE,
    created_at TIMESTAMP    NOT NULL DEFAULT NOW()
);
```

The table is created automatically by the first command (`CREATE TABLE IF NOT EXISTS`).
All values are sent as query parameters (`$1, $2, ...`), so SQL injection is not possible.
