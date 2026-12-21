#!/usr/bin/env bash
set -euo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
src=${1:-"$root/bin/v43_study/price.cpp"}
if [[ "$src" != /* ]]; then src="$PWD/$src"; fi
out="$root/bin/v43_study/price_test"
g++ -std=c++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
    "-DSOLVER=\"$src\"" "$root/research/experiments/v43/price_test.cpp" -o "$out"
"$out"
