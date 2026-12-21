set -euo pipefail
source low_power_check.sh
export WORKERS=${WORKERS:-4}
bash build.sh closegap
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D'])
(D/'checkgap.cpp').write_text(Path('audit36.cpp').read_text().split('static void inspectSmall()')[0]+Path("checkgap.inc").read_text())
PY
g++ -O3 -march=native -std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/closegap.cpp\"" "$D/checkgap.cpp" -o "$D/checkgap"
"$D/checkgap"
python3 casepost.py inspectgaps vault1 .041 closegap:WIDTH=18:PERIOD=3:BRIDGE=4:INSPECT=1 closegap:WIDTH=66:PERIOD=2:BRIDGE=2:INSPECT=1
policy=MODEL=4:SMOOTH=.4:CORR=.26:MINF=.00001:STAY=2:AROUND=1:MIX=0
arms=()
for x in BRIDGE=-1 BRIDGE=0 BRIDGE=1 BRIDGE=2 BRIDGE=3 BRIDGE=4:PERIOD=12:KEEPMAX=20 BRIDGE=2:KEEPMAX=80 BRIDGE=2:SHRINK=1 BRIDGE=3:LAYER=2:PERIOD=2 BRIDGE=4:LAYER=1:SHRINK=1:PERIOD=9 BRIDGE=3:LAYER=2:PERIOD=2:WIDTH=84:KEEPMAX=24;do arms+=("closegap:$x");done
python3 casepost.py bridgegain vault1 .321 "casetime:$policy" "${arms[@]}"
