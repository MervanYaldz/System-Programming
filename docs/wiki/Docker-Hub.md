# Docker Hub

Image name: `<school-username>/sis-project-app`, tags `v1.0` and `latest`.

```bash
docker login                 # school-email Docker Hub account
# in .env: DOCKERHUB_USER=<school-username>, IMAGE_TAG=v1.0
./scripts/start.sh           # builds the image
./scripts/push.sh            # pushes v1.0 and latest
```

Then on hub.docker.com: repository → Settings → make sure visibility is **Public**,
and put the link in README.md (Docker Hub section).
