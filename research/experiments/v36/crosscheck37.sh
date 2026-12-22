#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
regular=(slotlevy37 billturn37 patchshort37 billpatch37)
if [[ $(grep -c '^Verified .* products, .* original sets' ../v37/zip37.log || true) == '2' ]];then
 regular+=(zipwalk37 billzip37)
fi
echo "$(date -u) Compact settings ${regular[*]}"
python3 -u screen37.py range37first 1933600752 375693 v37c "${regular[@]}" --workers 6 --siblings 4 >../v37/range37first.log 2>&1
tail -7 ../v37/range37first.log
python3 -u screen37.py range37full 0 298431 v37c "${regular[@]}" --workers 3 --engine project --mode release --inputs ../research_v20/bench_shadow_holdout >../v37/range37full.log 2>&1
tail -7 ../v37/range37full.log
