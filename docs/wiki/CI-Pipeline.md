# CI Pipeline

`.github/workflows/ci.yml` runs on every push and PR to `main` and `develop`.

| Job | Steps |
|-----|-------|
| Shellcheck and rules | `shellcheck scripts/*.sh sis tests/e2e.sh`, fail if a docker-compose file exists |
| Build and test | install libpqxx + GoogleTest, CMake build, `ctest` against a PostgreSQL service container |
| Docker image | build the app image from `Dockerfile`, run `sis version` |
| End-to-end | `tests/e2e.sh` with real containers on the runner |

## Note: images from ECR Public (#32)
Anonymous pulls from Docker Hub failed on the runners with `unauthorized`. CI pulls the same
Docker Official Images from `public.ecr.aws/docker/library/...` and tags them as
`postgres:latest` / `ubuntu:24.04`, so the scripts and Dockerfile stay unchanged.
