set -eu
D=research/experiments/quarry
python3 "$D/analyze.py" quarry100 detail >$D/final100.log
grep 'matched 100 rows 600' $D/final100.log
bash "$D/contrast.sh"
python3 "$D/equivalence.py" >"$D/parity.log" 2>&1 || { tail -18 "$D/parity.log"|cut -c1-135; exit 1; }
cat "$D/parity.log"
bash "$D/shadow.sh"
python3 "$D/check.py" >"$D/check.log"
