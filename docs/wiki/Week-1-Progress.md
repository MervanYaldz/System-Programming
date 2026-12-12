# Week 1 Progress

## Done
- GitHub and Docker Hub accounts created with school email
- Repository created with `main` and `develop` branches
- Folder structure: `src/`, `include/`, `scripts/`, `tests/`
- LICENSE (MIT), .gitignore, first versions of INSTALL.md and MANUAL.md
- Skeleton scripts: start.sh, stop.sh, status.sh, reset.sh, push.sh
- README with architecture, quick start and roadmap
- Pull request template with a self-review checklist
- CMake build and a small CLI skeleton (`sis help`, `sis version`)
- `.env.example` + `scripts/common.sh` (shared helpers for all scripts)
- Milestones for 3 weeks and issues #1–#8

## Decisions
- Workflow: `feature/*` -> PR -> `develop` -> PR -> `main`
- All config comes from `.env` so no password is hardcoded in scripts

## Next week
- PostgreSQL container with named volume and private network
- Dockerfile for the C++ app
- `pg_isready` wait loop, `stop.sh`, `status.sh`, first Docker Hub push
