#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
app=../../tools/cf_local.py
source allow_failed.sh
source historical.sh
jobs=${WORKERS:-4}
for stage in "$@"; do
 case "$stage" in
  fit)
   history_fit assign.py --test
   history_fit assign.py
   python3 "$app" generate "$D/cases/refine" --seed 991351783 --siblings 4 --suite families_assigned.json -j "$jobs"
   python3 "$app" check "$D/cases/refine" -j "$jobs"
   local_panel v20cf v4 v6 v10 v17 v17q v17d v26b --tag refine --inputs "$D/cases/refine" --share sample --workers "$jobs" --shuffle 722345
   python3 "$app" verify refine -j "$jobs"
   view refine
   history_fit fit.py families_prior.json refine --keep 1 --update .61 --shapes
   shasum -a 256 families_lock.json families_prior.json
   ;;
  decision)
   for variant in lock prior legacy;do
    source=families_$variant.json
    if [ "$variant" = legacy ];then source=legacy;fi
    python3 "$app" generate "$D/cases/review$variant" --seed 222376919 --siblings 4 --suite "$source" -j "$jobs"
    if [ "$variant" != legacy ];then python3 "$app" check "$D/cases/review$variant" -j "$jobs";fi
    local_panel v20cf v10 v14 v21 v22 v23 v24 --tag "review$variant" --inputs "$D/cases/review$variant" --workers "$jobs" --shuffle 552461
    python3 "$app" verify "review$variant" -j "$jobs"
   done
   view reviewlock reviewprior reviewlegacy
   history_fit decision.py
   ;;
  audit)
   for i in 1 2;do
    seed=3206515019; if [ "$i" = 2 ];then seed=7800696113;fi
    shuf=$((61420+i*127))
    python3 "$app" generate "$D/cases/auditprior$i" --suite families_prior.json --seed "$seed" --siblings 4 -j "$jobs"
    python3 "$app" check "$D/cases/auditprior$i" --deep --workers "$jobs"
    local_panel v20cf v36 v36b --tag "auditprior$i" --inputs "$D/cases/auditprior$i" --workers "$jobs" --shuffle "$shuf"
    python3 "$app" verify "auditprior$i" --workers "$jobs"
   done
   paths=(legacy=auditlegacy1,auditlegacy2 oldlaw=auditoldlaw1,auditoldlaw2 rebuilt=auditupdated1,auditupdated2 assigned=auditprior1,auditprior2)
   view auditprior1 auditprior2
   history_fit assessment.py ../../results/cf_local/both "${paths[@]}"
   for reference in mean 20 23;do history_fit readout.py "$reference" "${paths[@]}";done
   ;;
  *) echo "Unknown requested stage $stage" >&2; exit 1 ;;
 esac
done
