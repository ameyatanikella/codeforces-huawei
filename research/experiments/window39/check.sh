set -euo pipefail
D=research/experiments/window39
python3 "$D/report.py" |tee "$D/summary.log"
python3 research/experiments/quarry/analyze.py window39c100 detail >"$D/screen.log"
grep -E '^v39|^v38|^repeat|^v36' "$D/screen.log"
python3 "$D/tangent.py" >"$D/tangent.log" &
p=$!
python3 "$D/certify.py" >"$D/valid.log" 2>&1 || { tail -14 "$D/valid.log" | cut -c1-160; exit 1; }
wait "$p"
cat "$D/tangent.log"
tail -8 "$D/valid.log"
