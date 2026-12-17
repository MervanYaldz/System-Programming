# Demo Script (about 8 minutes)

Prepare before the presentation:

```bash
cd System-Programming
git checkout main && git pull
cp -n .env.example .env          # set DB_PASSWORD and DOCKERHUB_USER
./scripts/reset.sh -y            # start from a clean state
docker pull postgres:latest      # avoid waiting for the download in the demo
```

Open in the browser: GitHub repo (Insights, PRs, Issues, Actions, Wiki), Docker Hub page.

## 1. Start the system (2 min)

```bash
./scripts/start.sh
```

Explain while it runs:
- network `sis-network` (bridge) and volumes `sis-pgdata`, `sis-logs` are created only if missing
- PostgreSQL container has **no `-p`**: it is reachable only inside the private network
- the script waits with `pg_isready` before building and running the app
- the app container runs `sis ping` to prove container-to-container networking

Run it **a second time** to show idempotency:

```bash
./scripts/start.sh               # "already exists", "already running" – no error
./scripts/status.sh
```

## 2. CRUD cycle (3 min)

```bash
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis add --id 1002 --name Ayşe --surname Demir --dept EEE --email ayse@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis list
./sis delete --id 1002
./sis list
```

Error handling and rollback:

```bash
./sis add --id 1001 --name Veli --surname Kaya --dept CSE --email veli@school.edu
#   ERROR: add: a student with id 1001 already exists   (transaction rolled back)
./sis add --id 12a --name X --surname Y --dept CSE --email x@y.com
#   ERROR: add: id must contain only digits, got '12a'
./sis add --id 1003 --name Can --surname Ak --dept CSE --emial can@school.edu
#   ERROR: add: unknown option --emial
./sis update --id 9999 --dept SE
#   ERROR: update: no student with id 9999
echo $?                          # 1
```

## 3. Persistence (1 min)

```bash
./scripts/stop.sh                # containers + network removed, volume kept
./scripts/start.sh
./sis list                       # student 1001 is still there
docker run --rm -v sis-logs:/logs ubuntu:24.04 tail -5 /logs/sis.log
```

## 4. Tests, shellcheck, CI (1 min)

```bash
shellcheck scripts/*.sh sis      # no output = clean
ls docker-compose* 2>/dev/null || echo "no docker-compose file"
cmake -S . -B build && cmake --build build && ctest --test-dir build
```

Show the green GitHub Actions run and the three jobs (shellcheck, build-and-test, docker image).

## 5. Docker Hub and GitHub (1 min)

- Docker Hub: public image `sis-project-app`, tags `v1.0` and `latest`
- `./scripts/push.sh` (explain, do not need to run)
- GitHub: release `v1.0`, PR list with self-review checklist, issues, milestones, wiki

## 6. Clean up

```bash
./scripts/reset.sh               # asks for confirmation
./scripts/status.sh              # everything "not created"
```
