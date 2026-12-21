#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
app=../../tools/cf_local.py
source allow_failed.sh
source historical.sh
python3 "$app" generate "$D/cases/finalist" --suite families_finalist.json --seed 839450715 --siblings 4 --workers "${WORKERS:-4}"
python3 "$app" check "$D/cases/finalist" --workers "${WORKERS:-4}"
local_panel v20cf v4 v6 v10 v17 v17q v17d v26b --tag tune04 --inputs "$D/cases/finalist" --share sample --workers "${WORKERS:-4}" --shuffle 84257
view tune04
history_fit fit.py families_lock.json tune04 --keep 1 --update .61 --shapes
shasum -a 256 -c locked_methods.sha256
history_fit assign.py > option.log
shasum -a 256 families_assigned.json >assigned.sha256
