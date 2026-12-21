set -eu
D=research/experiments/launch
bash "$D/pack.sh" ember fireline >"$D/stagepack.log" 2>&1 || { head -12 "$D/stagepack.log"|cut -c1-130; exit 1; }
python3 research/experiments/quarry/equivalence.py ember fireline >"$D/stageeq.log" 2>&1
cat "$D/stageeq.log"
bash "$D/confirm.sh" etaprice100 ember fireline
python3 "$D/verify.py" etaprice100|tee "$D/price_verified.log"
