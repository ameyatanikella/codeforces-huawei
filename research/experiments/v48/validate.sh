set -euo pipefail
D=research/experiments/v48
arm=$1
B=bin/v48_study
R=research/results/v48
bash "$D/smoke.sh" $arm
python3 "$D/verify.py" $arm >"$R/${arm}_parity.log" 2>"$B/verify.err" &
v=$!
python3 "$D/audit.py" "$B/${arm}_readable.cpp" >"$R/${arm}_audit.log" 2>"$B/audit.err" &
a=$!
D=bin/v48_study bash research/experiments/v36/checkwin.sh $arm 2>"$B/win.err"
wait "$a"
wait "$v"
bash "$D/exact.sh" $arm >"$R/${arm}_exact.log"
tail -1 "$R/${arm}_parity.log"
cat "$R/${arm}_audit.log"
tail -6 "$R/${arm}_exact.log"
