#!/bin/bash
# Run from the project root without simultaneous benchmarks.
set -euo pipefail
R=research/results/v38_followup
D=research/experiments/v38_reconnect
F=research/experiments/v38_followup
B=bin/v38_reconnect
unset ROUTE_TL ROUTE_RNG
D=$B bash research/experiments/v36/checkwin.sh v38b
echo "Windows timer syntax passed."
python3 "$F/audit.py" v38b | tee "$R/sanitizer.log"
VERIFY_STD=c++23 python3 "$D/verify.py" "$B/v38b_readable.cpp" "$B/v38b.cpp" versions/compact/v38_original.cpp versions/compact/v38.cpp | tee "$R/fixed.log"

