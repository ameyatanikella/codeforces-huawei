#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
D="${CF_LOCAL_DIR:-$(cd ../../.. && pwd)/bin/cf_local}"
app=../../tools/cf_local.py
source allow_failed.sh
source historical.sh
test -r families_lock.json
shasum -a 256 families_lock.json
for i in 1 2;do
 seed=3206515019; if [ "$i" = 2 ];then seed=7800696113;fi
 shuf=$((61420+i*127))
 for type in updated previous;do
  suite=families_lock.json
  if [ "$type" = previous ];then suite=legacy;fi
  python3 "$app" generate "$D/cases/audit$type$i" --suite "$suite" --seed "$seed" --siblings 4
  if [ "$type" = updated ];then python3 "$app" check "$D/cases/audit$type$i" --deep;fi
 done
 for task in updated legacy oldlaw;do
  type=previous; mode=(--mode sim)
  if [ "$task" = updated ];then type=updated;fi
  if [ "$task" = legacy ];then mode=(--mode screen --seconds 1.95 --engine project);fi
  local_panel v20cf v36 v36b --tag "audit$task$i" --inputs "$D/cases/audit$type$i" --workers "${WORKERS:-4}" --shuffle "$shuf" "${mode[@]}"
  python3 "$app" verify "audit$task$i" --workers "${WORKERS:-4}"
 done
done
view auditlegacy1 auditlegacy2 auditoldlaw1 auditoldlaw2 auditupdated1 auditupdated2
history_fit assessment.py ../../results/cf_local/frozen legacy=auditlegacy1,auditlegacy2 oldlaw=auditoldlaw1,auditoldlaw2 rebuilt=auditupdated1,auditupdated2
for reference in mean 20 23;do
 history_fit readout.py "$reference" legacy=auditlegacy1,auditlegacy2 oldlaw=auditoldlaw1,auditoldlaw2 rebuilt=auditupdated1,auditupdated2
done
