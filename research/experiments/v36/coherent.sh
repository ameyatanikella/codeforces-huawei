set -euo pipefail
source low_power_check.sh
arms=(blue2 rotary mutual partway parted rowsopt)
python3 candidatec.py "${arms[@]}"
if [[ "${1:-}" == --dry ]];then exit 0;fi
python3 progression.py coherent01 4672110517 642800 "${arms[@]}"
python3 pairedc.py coherent01 --control blue2 --arms "${arms[@]:1}"
python3 - <<'PY'
from factorc import analyze
analyze('coherent01',{'pivot':[('rotary','blue2'),('mutual','blue2')],
     'split':[('partway','blue2'),('parted','blue2')],
     'rotations':[('rowsopt','blue2')],
     'joint_only':[('mutual','rotary')],
     'two_directions':[('parted','partway')]})
PY
