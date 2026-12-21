#!/bin/bash
# Reuse the same bytes and exposure of the two initial broad panels.
set -euo pipefail
cd "$(dirname "$0")"
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
app=../../tools/cf_local.py
source allow_failed.sh
for i in 1 2; do
  tag=archive0$i
  shuf=415601; if [ "$i" = 2 ];then shuf=100822;fi
  local_panel v20cf --tag "$tag" --inputs "$D/cases/pool$i" --share typical --workers "${WORKERS:-4}" --shuffle "$shuf"
  python3 "$app" verify "$tag" --workers "${WORKERS:-4}"
done
python3 history_views.py mix01 mix02
