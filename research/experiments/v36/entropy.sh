set -euo pipefail
source low_power_check.sh
arms=(counter)
args=(APPLY=0 FACTORQ=.089 GEOMETRY=0 COMMON=0:GEOMETRY=0 INFER=0 INFER=1:GEOMETRY=.6 VARYQ=1 FACTORQ=.16 FACTORQ=.053 FACTORQ=.29 APPLY=1 APPLY=2 INFER=.4:GEOMETRY=.35 INFER=-.65:GEOMETRY=-.6)
for j in "${!args[@]}";do arms+=("ep$j=slackprice:${args[j]}");done
python3 cftrial.py market01 873606449 602175 "${arms[@]}" "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py market01 --control counter
 python3 pairedc.py market01 --control v27b
 python3 - <<'PY'
from factorc import analyze
analyze('market01',dict(rebalance=[('ep1','ep4'),('ep2','ep0')],area=[('ep4','ep0'),('ep1','ep2')],complete=[('ep1','ep0')],inverse=[('ep1','ep13')],vary=[('ep6','ep1')],separate=[('ep10','ep11')],coupling=[('ep2','ep3')]))
PY
fi
