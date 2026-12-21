set -eo pipefail
D=research/experiments/sparrow
B=bin/sparrow
args=()
python3 "$D"/murre.py select
for v in "$@";do
 if python3 "$D"/murre.py "$v";then
  args+=("$v" "${v}_min")
 fi
done
if test "${#args[@]}" -gt 0;then
 bash "$D"/compile.sh "${args[@]}"
 for v in "${args[@]}";do
  if [[ "$v" != *_min ]]; then
   python3 "$D"/check.py "$v"
   python3 "$D"/lexcmp.py "$v"
  fi
 done
fi
echo 'release checks finished'
# Serialize the local memory check with the following timed screen.
if test "${#args[@]}" -gt 0; then
 python3 - <<'PY'
from pathlib import Path
import time
t=time.monotonic()
while time.monotonic()-t<75 and not Path('bin/sparrow/murre_peak.done').exists():time.sleep(.3)
PY
fi
