#!/bin/bash
set -euo pipefail
export BINDIR=${BINDIR:-/tmp/ic23}
python3 build17.py
python3 verify_lift.py
g++ -O1 -std=c++20 -march=native -Wall -fsanitize=address,undefined -fno-sanitize-recover=all verify_lift.cpp -o "$BINDIR/verify_lift"
"$BINDIR/verify_lift" 2>&1 |tee extra.log
