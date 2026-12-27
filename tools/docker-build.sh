#!/bin/sh
# Run a command in the rem3d-build image, in this checkout.
#   tools/docker-build.sh                      # open a shell
#   tools/docker-build.sh python3 compile.py
# The checkout is mounted at its own path. In a git worktree the main checkout is mounted instead, when it holds
# the worktree, so that git and links to the shared orig/ and tools_cache/ resolve.
set -eu
REPO=$(cd "$(dirname "$0")/.." && pwd -P)
IMAGE=${REM3D_IMAGE:-rem3d-build}
MOUNT=$REPO
if COMMON=$(git -C "$REPO" rev-parse --path-format=absolute --git-common-dir 2>/dev/null); then
    MAIN=$(dirname "$COMMON")
    case "$REPO/" in
    "$MAIN"/*) MOUNT=$MAIN ;;
    esac
fi
# Rebuild the image when docker/ changes.
WANT=$(cat "$REPO/docker/Dockerfile" "$REPO/docker/requirements.txt" | cksum | cut -d' ' -f1)
HAVE=$(docker image inspect -f '{{ index .Config.Labels "rem3d.docker-hash" }}' "$IMAGE" 2>/dev/null || true)
if [ "$WANT" != "$HAVE" ]; then
    echo "docker-build: building $IMAGE" >&2
    docker build --platform linux/amd64 --label "rem3d.docker-hash=$WANT" -t "$IMAGE" "$REPO/docker" >&2
fi
if [ $# -eq 0 ]; then set -- bash; fi
TTY=""
if [ -t 0 ] && [ -t 1 ]; then TTY="-it"; fi
# shellcheck disable=SC2086
exec docker run --rm $TTY --platform linux/amd64 -v "$MOUNT:$MOUNT" -w "$REPO" "$IMAGE" "$@"
