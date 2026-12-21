set -euo pipefail
source low_power_check.sh
python3 makefactor.py
arms=()
for b in 0 1;do for g in 0 1 2;do for c in 0 1;do arms+=("join$b$g$c");done;done;done
python3 cftrial.py factor01 2119946613 630932 "${arms[@]}" --baseline v36 "$@"
if [ "${1:-}" != '--dry' ];then
  python3 pairedc.py factor01 --control v27b
  python3 pairedc.py factor01 --control v36
  python3 factorc.py factor01
fi
