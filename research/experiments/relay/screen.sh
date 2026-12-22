set -eu
D=research/experiments/relay
tag=${1:-relay100}
case "$tag" in *[!A-Za-z0-9_-]*) echo "Use a simple run name" >&2; exit 2;; esac
if [ -e "bin/cf_local/runs/$tag" ]; then
 echo "Run already present. Choose an unused name as the first argument." >&2
 exit 2
fi
log=$D/$tag-screen.log
cp versions/compact/v38_original.cpp $D/repeat38.cpp
python3 - <<'PY'
from pathlib import Path
d=Path('research/experiments/relay')
s=Path('versions/compact/relay.cpp').read_text().replace('knob("SAVES",3100)','knob("SAVES",0)').replace('knob("EPOCH",4)','knob("EPOCH",0)').replace('knob("STORE",1024)','knob("STORE",0)').replace('knob("WALK",.857)','knob("WALK",.938)')
for k in ['"SAVES",0','"EPOCH",0','"STORE",0','"WALK",.938']:assert k in s
(d/'noArchive.cpp').write_text(s)
PY
python3 research/tools/cf_local.py run v38_original v36d $D/repeat38.cpp relay $D/noArchive.cpp --inputs bin/cf_local/cases/s1217a --std 23 --tag "$tag" --baseline v38_original -j 9 --no-control > "$log" 2>&1 || { tail -14 "$log"; exit 1; }
tail -9 "$log"
python3 "$D/calibrate.py" "$tag" detail
