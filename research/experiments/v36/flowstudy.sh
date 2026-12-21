set -eu
source low_power_check.sh
bash build.sh flowfit
python3 - <<'PY'
from pathlib import Path
import os
p=Path(os.environ['D'])/'checkcells.cpp'
p.write_text(Path('audit36.cpp').read_text().split('static void inspectSmall()')[0]+Path('checkcells.inc').read_text())
PY
g++ -O3 -std=c++20 -march=native -DPACKED_FIELDS -DSOLVER="\"$D/flowfit.cpp\"" "$D/checkcells.cpp" -o "$D/checkcells"
"$D/checkcells"
python3 flowstudy.py
