set -euo pipefail
bash build.sh intervals
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
(D/'checkintervals.cpp').write_text(h[:h.index('static void inspectSmall()')]+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+Path('checkintervals.inc').read_text())
PY
g++ -O2 -march=native -std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/intervals.cpp\"" "$D/checkintervals.cpp" -o "$D/checkintervals"
"$D/checkintervals"
