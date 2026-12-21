set -euo pipefail
D=research/experiments/v47
B=bin/v47_study
R=research/results/v47
bash "$D/smoke.sh" revprice
python3 "$D/verify.py" revprice >"$R/revprice_parity.log" 2>"$B/verify.err" &
v=$!
python3 "$D/audit.py" "$B/revprice_readable.cpp" >"$R/revprice_audit.log" 2>"$B/audit.err" &
a=$!
D=bin/v47_study bash research/experiments/v36/checkwin.sh revprice 2>"$B/win.err"
wait "$a"
wait "$v"
bash "$D/exact.sh" revprice >"$R/revprice_exact.log"
tail -1 "$R/revprice_parity.log"
cat "$R/revprice_audit.log"
tail -6 "$R/revprice_exact.log"
