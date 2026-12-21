set -euo pipefail
source low_power_check.sh
arms=(studyc
  u0=positionc:PLACE=8 u1=positionc:CELLS=0 u2=positionc:LAYER=0 u3=positionc
  u4=positionc:PLACE=1 u5=positionc:PLACE=2 u6=positionc:PLACE=3 u7=positionc:PLACE=4
  u8=positionc:LAYER=-.75 u9=positionc:CELLS=8:ROUNDS=3
  u10=positionc:LAYER=1.2:FRACTION=.7 u11=positionc:ROW=0:COMMONQ=0)
python3 cftrial.py positions01 8952011715 757240 "${arms[@]}" --baseline studyc "$@"
if [ "${1:-}" != '--dry' ];then
 python3 pairedc.py positions01 --control v36c
 python3 pairedc.py positions01 --control studyc
 python3 - <<'PY'
from factorc import analyze
analyze('positions01',dict(overhead=[('u0','studyc')],bins=[('u3','u2')],correction=[('u3','u0')],
     outgoing=[('u4','u0'),('u6','u5')],incoming=[('u5','u0'),('u6','u4')],
     dynamic=[('u7','u0'),('u3','u6')],reverse=[('u3','u8')],shorter=[('u9','u3')]))
PY
 python3 position_stats.py positions01
fi
