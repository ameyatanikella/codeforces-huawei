set -euo pipefail
D=research/experiments/altitude
python3 "$D/separate.py" aloft100 |tee -a "$D/audit.log"
python3 "$D/paired.py" aloft100 > "$D/contrast.log"
python3 "$D/paired.py" ascent100 aloft100 > "$D/both.log"
python3 "$D/quality.py" ascent100 aloft100 > "$D/quality.log"
python3 "$D/load.py" ascent100 aloft100 > "$D/load.log"
python3 "$D/drill.py" ascent100 aloft100 > "$D/families.log"
python3 "$D/policy.py" ascent100 aloft100 |tee "$D/selection-test.log"
grep -E 'vs v38mean |vs v39b ' "$D/both.log"
test ! -e versions/compact/glide.cpp && test ! -e research/sources/former_names/solver_glide.cpp
cp bin/altitude/hybrid.cpp research/sources/former_names/solver_glide.cpp
GOAL=65000 python3 research/experiments/v36/packseq.py research/sources/former_names/solver_glide.cpp versions/compact/glide.cpp |tee "$D/pack3.log"
bash "$D/verifyboth.sh"
