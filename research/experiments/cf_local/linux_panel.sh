#!/bin/bash
# Compile before running, use distinct output roots and identical seeds on both platforms.
set -euo pipefail
cd "$(dirname "$0")"
base="$(cd ../../.. && pwd)/bin/cf_local"
tag=${1:?give this run a name}
input=${2:?name of case set in bin/cf_local/cases}
shift 2
export INPUTS="$base/cases/$input"
for standard in 20 23; do
  bash linux.sh "$standard" run v36 v36b "$@" --inputs /cases --tag "$tag" --shuffle 61547 --workers "${WORKERS:-2}" || {
    if [ ! -e "$base/gnu$standard/runs/$tag/checksums.json" ]; then exit 1; fi
  }
  bash linux.sh "$standard" verify "$tag" --workers "${WORKERS:-2}"
  bash linux.sh "$standard" compare "$tag" --arms v36 v36b --output "/output/runs/$tag/review"
done
