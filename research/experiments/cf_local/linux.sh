#!/bin/bash
# The images are pinned to the official linux/amd64 manifests for gcc:13.2.0 and gcc:14.2.0.
set -euo pipefail
base="$(cd "$(dirname "$0")/../../.." && pwd)/bin/cf_local"
base="${CF_LOCAL_DIR:-$base}"
case "${1:?choose 20 or 23}" in
 20) digest=1a329d91cbe1d4b38053041a5f5606b428f3d9ff851592eaf968e0286df32c4b ;;
 23) digest=82549aa8f90ada3236a8be70c74543132a76662ef33f0c3271ed802b81584a82 ;;
 *) echo 'choose 20 or 23' >&2;exit 2;;
esac
standard=$1
shift
binary="docker.io/library/gcc@sha256:$digest"
if [ "${1:-}" = pull ];then
 docker pull --platform linux/amd64 "$binary"
 exit 0
fi
mkdir -p "$base/gnu$standard"
common=(--rm --platform linux/amd64 --network=none --read-only --pids-limit=128 --cap-drop=ALL --security-opt=no-new-privileges --hostname cf-workbench --tmpfs /tmp:exec,size=800m --env CF_LOCAL_DIR=/output --env PYTHONDONTWRITEBYTECODE=1 --workdir /cf --mount "type=bind,source=$base/portable,target=/cf,readonly" --mount "type=bind,source=$base/gnu$standard,target=/output")
if [ -n "${INPUTS:-}" ];then
 common+=(--mount "type=bind,source=$INPUTS,target=/cases,readonly")
fi
if [ "${1:-}" = info ];then
 docker run --pull=never "${common[@]}" "$binary" sh -ec 'uname -m;g++ -dumpfullversion;g++ -dumpmachine;python3 --version'
elif [ "${1:-}" = selftest ];then
 docker run --pull=never "${common[@]}" "$binary" python3 research/experiments/cf_local/check_harness.py gnu "$standard"
elif [ "${1:-}" = summary ] || [ "${1:-}" = compare ] || [ "${1:-}" = generate ];then
 docker run --pull=never "${common[@]}" "$binary" python3 research/tools/cf_local.py "$@"
else
 docker run --pull=never "${common[@]}" "$binary" python3 research/tools/cf_local.py "$@" --engine gnu --std "$standard"
fi
