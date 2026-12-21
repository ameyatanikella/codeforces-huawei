set -euo pipefail
source low_power_check.sh
arms=($(python3 slotarms.py))
python3 cftrial.py slots01 2144002951 334618 "${arms[@]}" --baseline v36 "$@"
if [ "${1:-}" != --dry ];then
 python3 pairedc.py slots01 --control v36
 python3 pairedc.py slots01 --control v27b
 python3 slotstats.py slots01
fi
