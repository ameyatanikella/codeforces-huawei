#!/bin/bash
# Compile and validate from staged sources only. Fetch both compilers first.
set -euo pipefail
cd "$(dirname "$0")"
for standard in "$@";do
  bash linux.sh "$standard" info
  bash linux.sh "$standard" selftest
  bash linux.sh "$standard" probe --reps 3
  bash linux.sh "$standard" build v20 v27b v36 v36b --mode sim
  bash linux.sh "$standard" run v36 v36b --inputs research/tests/ex --tag public --workers 1
  bash linux.sh "$standard" verify public --workers 1
done
