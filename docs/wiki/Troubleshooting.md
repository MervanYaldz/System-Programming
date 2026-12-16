# Troubleshooting

| Problem | Fix |
|---------|-----|
| `docker daemon is not running` | start Docker, or add your user to the `docker` group and log in again |
| `.env not found, using .env.example` | `cp .env.example .env` and set a real password |
| `PostgreSQL did not become ready` | `docker logs sis-db`; often a volume from another postgres major version → `./scripts/reset.sh -y` |
| `password authentication failed` | password in `.env` changed after the volume was created → `reset.sh -y` (deletes data) |
| `./sis`: database container is not running | run `./scripts/start.sh` first |
| `image ... not found` | run `./scripts/start.sh` (it builds the image) |
| Turkish letters look broken in `list` | use a UTF-8 terminal (`locale` should show UTF-8) |
