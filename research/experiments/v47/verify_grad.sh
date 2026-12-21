set -euo pipefail
D=research/experiments/v47
B=bin/v47_study
R=research/results/v47
bash "$D/smoke.sh" grad
python3 "$D/verify.py" grad >"$R/grad_parity.log" 2>"$B/verify.err" &
v=$!
python3 "$D/audit.py" "$B/grad_readable.cpp" >"$R/grad_audit.log" 2>"$B/audit.err" &
a=$!
D=bin/v47_study bash research/experiments/v36/checkwin.sh grad 2>"$B/win.err"
wait "$a"
wait "$v"
bash "$D/exact.sh" grad >"$R/grad_exact.log"
tail -1 "$R/grad_parity.log"
cat "$R/grad_audit.log"
tail -6 "$R/grad_exact.log"
