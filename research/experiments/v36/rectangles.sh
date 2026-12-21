set -euo pipefail
export WORKERS=${WORKERS:-4}
bash build.sh rectdp
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D'])
(D/'rectcheck.cpp').write_text(Path('audit36.cpp').read_text().split('static void inspectSmall()')[0]+Path("rectcheck.inc").read_text())
PY
g++ -O3 -march=native -std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/rectdp.cpp\"" "$D/rectcheck.cpp" -o "$D/rectcheck"
"$D/rectcheck"
python3 casepost.py rectify vault1 .054 rectdp rectdp:REP=6
