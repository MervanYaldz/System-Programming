# Release Checklist (v1.0)

- [ ] PR `feature/final-docs` → `develop` merged, CI green
- [ ] Release PR `develop` → `main` merged, CI green
- [ ] Tag: `git checkout main && git pull && git tag -a v1.0 -m "SIS v1.0" && git push origin v1.0`
- [ ] GitHub Release created from tag `v1.0` (attach slides PDF)
- [ ] `./scripts/push.sh` → `v1.0` and `latest` on Docker Hub, repository is public
- [ ] Real Docker Hub link in README.md
- [ ] Issues #8, #29, #30, #32 closed; project board cards in Done
- [ ] Wiki pages copied from `docs/wiki/`
- [ ] Zip `STUDENTNUMBER - NAME - SURNAME.zip` uploaded to Blackboard
