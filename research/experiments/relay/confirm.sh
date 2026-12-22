set -eu
D=research/experiments/relay
tag=${1:-weave100}
case "$tag" in *[!A-Za-z0-9_-]*) exit 2;; esac
if [ -e "bin/cf_local/runs/$tag" ];then echo "Choose a new tag";exit 2;fi
log=$D/$tag.log
python3 $D/weave.py
python3 - <<'PY'
from pathlib import Path
p=Path('research/sources/former_names/solver_weave.cpp')
s=p.read_text().replace('knob("CADENCE",2048)','knob("CADENCE",512)').replace('knob("SPANMAX",96)','knob("SPANMAX",56)')
assert '"CADENCE",512' in s and '"SPANMAX",56' in s
Path('research/sources/former_names/solver_weave_short.cpp').write_text(s)
PY
python3 research/tools/cf_local.py run v38_original v36d $D/repeat38.cpp relay research/sources/former_names/solver_weave_short.cpp --inputs bin/cf_local/cases/s1217a --std 23 --tag "$tag" --baseline v38_original -j 9 --no-control > "$log" 2>&1 || { tail -14 "$log"; exit 1; }
tail -9 "$log"
python3 "$D/calibrate.py" "$tag" detail
