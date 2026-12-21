if [ -f ../v36/low_power_check.sh ]; then source ../v36/low_power_check.sh; fi
#!/bin/bash
# Preserve zero scores. The driver exits nonzero on a solver failure, but
# a complete table is still valid evidence. Incomplete batches remain fatal.
local_panel() {
  if python3 "$app" run "$@";then return 0;fi
  local tag='' previous=''
  for arg in "$@";do
    if [ "$previous" = --tag ];then tag="$arg";fi
    previous="$arg"
  done
  if [ -z "$tag" ];then return 1;fi
  python3 "$app" verify "$tag" --workers "${WORKERS:-4}"
  python3 - "$D/runs/$tag/scores.csv" <<'PY'
import csv,sys
rows=[r for r in csv.DictReader(open(sys.argv[1]))if int(r['valid'])==0]
if not rows:raise SystemExit(1)
print('Retained failed attempts as zeroes',len(rows))
for r in rows[:10]:print(r['file'],r['arm'],r['status'])
PY
}
