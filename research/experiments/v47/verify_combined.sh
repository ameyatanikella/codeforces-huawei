set -euo pipefail
D=research/experiments/v47
B=bin/v47_study
R=research/results/v47
bash "$D/smoke.sh" combined
python3 "$D/verify.py" combined >"$R/combined_parity.log" 2>"$B/verify.err" &
v=$!
python3 "$D/audit.py" "$B/combined_readable.cpp" >"$R/combined_audit.log" 2>"$B/audit.err" &
a=$!
D=bin/v47_study bash research/experiments/v36/checkwin.sh combined 2>"$B/win.err"
wait "$a"
wait "$v"
bash "$D/exact.sh" combined >"$R/combined_exact.log"
tail -1 "$R/combined_parity.log"
cat "$R/combined_audit.log"
tail -6 "$R/combined_exact.log"
