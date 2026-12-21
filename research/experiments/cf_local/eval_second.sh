#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
app=../../tools/cf_local.py
source allow_failed.sh
source historical.sh
bash interleave.sh
bash exact_replay.sh
history_fit fit.py families_second.json mix01 mix02 --keep 4 --shapes
python3 "$app" generate "$D/cases/pool3" --suite families_second.json --seed 468301743 --siblings 4 --workers "${WORKERS:-4}"
python3 "$app" check "$D/cases/pool3" --workers "${WORKERS:-4}"
local_panel v20cf v4 v6 v10 v17 v17q v17d v26b --tag mix03 --inputs "$D/cases/pool3" --share sample --workers "${WORKERS:-4}" --shuffle 530183
local_panel v20cf v26b --tag repeat03 --inputs "$D/cases/pool3" --share sample --solver-seed 3214567 --workers "${WORKERS:-4}" --shuffle 530183
view mix03 repeat03
history_fit fit.py families_finalist.json mix03 --repeated repeat03 --keep 1 --shapes
