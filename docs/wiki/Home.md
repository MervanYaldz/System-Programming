# SIS – Student Information System with Docker

C++17 command-line app that keeps student records (ID, name, surname, department, e-mail)
in PostgreSQL. Two containers on a private Docker network, managed by Bash scripts
(no Docker Compose).

## Pages
- [Architecture](Architecture)
- [Bash Scripts](Bash-Scripts)
- [Testing](Testing)
- [CI Pipeline](CI-Pipeline)
- [Docker Hub](Docker-Hub)
- [Troubleshooting](Troubleshooting)
- [Release Checklist](Release-Checklist)
- Weekly notes: [Week 1](Week-1-Progress) · [Week 2](Week-2-Progress) · [Week 3](Week-3-Progress)

## Quick start
```bash
cp .env.example .env      # set DB_PASSWORD and DOCKERHUB_USER
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./scripts/stop.sh
```
