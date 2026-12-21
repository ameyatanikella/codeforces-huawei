#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
source low_power_check.sh
arms=(blue2 rotary predict bend distribute cooperate)
if [ "${1:-}" != '--dry' ];then
 grep -q '^Checked 4050 slot assignments' slotcheck114_s.log
 grep -q '^Checked 8000 folding decisions' foldcheck115_s.log
 grep -q '^Cut bounds verified' related.log
 grep -q '15191657' flowstudy.log
fi
python3 candidatec.py "${arms[@]}"
if [ "${1:-}" == '--dry' ];then exit 0;fi
python3 progression.py compact02 7763613093 633027 "${arms[@]}"
for ref in blue2 rotary;do python3 pairedc.py compact02 --control "$ref" --arms "${arms[@]:2}";done
python3 - <<'PY'
from factorc import analyze
pairs=lambda k:[(k,b)for b in ['blue2','rotary']]
analyze('compact02',dict(predict=pairs('predict'),fold=pairs('bend'),scatter=pairs('distribute'),
     cut=pairs('cooperate'),group_moves=pairs('bend')+pairs('distribute'),
     scores=pairs('predict')+pairs('cooperate')))
PY
