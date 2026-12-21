#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
app=../../tools/cf_local.py
source allow_failed.sh
python3 "$app" generate "$D/cases/pool1" --suite families_first.json --seed 1532901194 --siblings 1 --workers "${WORKERS:-4}"
python3 "$app" check "$D/cases/pool1" --workers "${WORKERS:-4}"
local_panel v4 v6 v10 v17 v17q v17d v26b --tag mix01 --inputs "$D/cases/pool1" --share typical --workers "${WORKERS:-4}" --shuffle 415601
python3 "$app" generate "$D/cases/pool2" --suite families_first.json --seed 2078547869 --siblings 1 --workers "${WORKERS:-4}"
python3 "$app" check "$D/cases/pool2" --workers "${WORKERS:-4}"
local_panel v4 v6 v10 v17 v17q v17d v26b --tag mix02 --inputs "$D/cases/pool2" --share typical --workers "${WORKERS:-4}" --shuffle 100822
