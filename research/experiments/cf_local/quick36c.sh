#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
for std in 23 20;do
  bash linux.sh "$std" run v36c --mode release --tag submit36c --inputs /cf/research/tests/ex --workers 1
  bash linux.sh "$std" verify submit36c --inputs /cf/research/tests/ex --workers 1
done
