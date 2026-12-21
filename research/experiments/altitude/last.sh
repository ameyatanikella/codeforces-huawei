set -euo pipefail
D=research/experiments/altitude
bash "$D/final.sh" glide100 v39b altitude glide
python3 "$D/final.py" glide100 |tee -a "$D/audit.log"
python3 "$D/paired.py" glide100 > "$D/last.log"
python3 "$D/paired.py" ascent100 aloft100 glide100 > "$D/three.log"
python3 "$D/quality.py" glide100 >> "$D/quality.log"
python3 "$D/load.py" glide100 >> "$D/load.log"
grep -E 'vs v38mean|vs v39b' "$D/last.log" "$D/three.log"
