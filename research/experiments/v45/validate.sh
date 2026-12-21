set -euo pipefail
D=research/experiments/v45
B=bin/v45_study
R=research/results/v45
bash "$D/smoke.sh" release
python3 "$D/verify.py" release >"$R/parity.log" 2>"$B/verify.err" &
v=$!
python3 "$D/audit.py" "$B/release_readable.cpp" >"$R/audit.log" 2>"$B/audit.err" &
a=$!
D=bin/v45_study bash research/experiments/v36/checkwin.sh release 2>"$B/win.err"
wait "$a"
wait "$v"
bash "$D/exact.sh" release >"$R/exact.log"
tail -1 "$R/parity.log"
cat "$R/audit.log"
tail -6 "$R/exact.log"
