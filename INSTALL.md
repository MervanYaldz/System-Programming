# Installation Guide

This guide explains how to install and run the Student Information System (SIS)
on Ubuntu. The application runs in Docker containers, so on the host you only
need Docker, Git and Bash. Building and testing without Docker is optional.

## 1. Requirements

| Tool | Version | Needed for |
|------|---------|------------|
| Ubuntu | 22.04 or 24.04 (other Linux distributions also work) | host system |
| Docker Engine | 24 or newer | running the containers |
| Git | any | cloning the repository |
| Bash | 4 or newer | orchestration scripts |
| shellcheck | optional | checking the scripts |
| CMake, g++, libpqxx-dev, libgtest-dev | optional | building and testing without Docker |

Docker Compose is **not** used. The containers are managed only by the Bash scripts in `scripts/`.

### Install Docker (Ubuntu)

```bash
sudo apt update
sudo apt install -y docker.io git
sudo systemctl enable --now docker
sudo usermod -aG docker "$USER"     # log out and log in again after this
docker run --rm hello-world         # check that Docker works
```

## 2. Get the code

```bash
git clone https://github.com/MervanYaldz/System-Programming.git
cd System-Programming
```

## 3. Configure the environment

All settings are read from a `.env` file. Create it from the example:

```bash
cp .env.example .env
nano .env
```

| Variable | Default | Description |
|----------|---------|-------------|
| `DB_NAME` | `sisdb` | PostgreSQL database name |
| `DB_USER` | `sisuser` | PostgreSQL user |
| `DB_PASSWORD` | `change_me` | PostgreSQL password, **change it** |
| `DB_PORT` | `5432` | port inside the private network |
| `NETWORK_NAME` | `sis-network` | private bridge network |
| `VOLUME_NAME` | `sis-pgdata` | named volume for database data |
| `LOG_VOLUME_NAME` | `sis-logs` | named volume for the application log |
| `DB_CONTAINER` | `sis-db` | name of the PostgreSQL container |
| `APP_CONTAINER` | `sis-app` | name of the application container |
| `DOCKERHUB_USER` | `your-school-username` | your Docker Hub user name |
| `IMAGE_NAME` | `sis-project-app` | application image name |
| `IMAGE_TAG` | `v1.0` | application image tag |

`.env` is listed in `.gitignore`, so the password is never committed.
If `.env` is missing, the scripts fall back to `.env.example` and print a warning.

## 4. Start the system

```bash
./scripts/start.sh
```

`start.sh` does the following, and it is safe to run more than once:

1. creates the network `sis-network` (if missing)
2. creates the volumes `sis-pgdata` and `sis-logs` (if missing)
3. starts the PostgreSQL container `sis-db` from `postgres:latest`
4. waits until PostgreSQL is ready with `pg_isready` (30 tries, 2 seconds apart)
5. builds the application image from the `Dockerfile`
6. runs the application container `sis-app`, which checks the database connection (`sis ping`)

When it finishes you should see:

```
[INFO]  Everything is up. Try: ./sis list   (status: ./scripts/status.sh)
```

## 5. Check the installation

```bash
./scripts/status.sh     # containers, network, volumes, DB readiness, image
./sis version           # sis version 1.0.0
./sis ping              # OK: connected to PostgreSQL
./sis list              # No students found.
```

See [MANUAL.md](MANUAL.md) for all commands.

## 6. Stop, reset

```bash
./scripts/stop.sh            # removes containers and network, keeps the data
./scripts/reset.sh           # removes containers, network AND volumes (asks first)
./scripts/reset.sh -y        # same, without the question
./scripts/reset.sh --images  # also removes the local application image
```

## 7. Use the image from Docker Hub (optional)

The image is public on Docker Hub, so you can run it without building:

```bash
docker pull <your-school-username>/sis-project-app:v1.0
```

`./sis` uses the image named in `.env` (`DOCKERHUB_USER/IMAGE_NAME:IMAGE_TAG`).

To publish a new version (only the owner of the image):

```bash
docker login                 # with the school e-mail Docker Hub account
./scripts/push.sh            # pushes IMAGE_TAG and latest
```

## 8. Build and test without Docker (optional)

```bash
sudo apt install -y build-essential cmake pkg-config libpqxx-dev libgtest-dev
cmake -S . -B build
cmake --build build -j"$(nproc)"
ctest --test-dir build --output-on-failure
```

Integration tests need a running PostgreSQL. They are skipped if `TEST_DB_NAME` is not set.
**The tests empty the `students` table**, so always use a separate test database:

```bash
TEST_DB_NAME=sisdb_test DB_HOST=localhost DB_USER=sisuser DB_PASSWORD=secret \
    ctest --test-dir build --output-on-failure
```

## 9. Troubleshooting

| Problem | Solution |
|---------|----------|
| `docker daemon is not running` | `sudo systemctl start docker`, or add your user to the `docker` group |
| `permission denied` on a script | `chmod +x scripts/*.sh sis` |
| `PostgreSQL did not become ready` | `docker logs sis-db`; check the password in `.env` |
| `password authentication failed` after changing `.env` | the old password is stored in the volume: run `./scripts/reset.sh -y` then `./scripts/start.sh` |
| `image ... not found. Run ./scripts/start.sh first` | run `./scripts/start.sh` (it builds the image) |
| `Set DOCKERHUB_USER in .env first` (push.sh) | put your Docker Hub user name in `.env` |
