set -euo pipefail
bash build.sh splitbeam
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
(D/'checksplit.cpp').write_text(h[:h.index('static void inspectSmall()')]+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+Path('checksplit.inc').read_text())
PY
g++ -O2 -march=native -std=c++20 -DPACKED_FIELDS -DSPLIT_CAP=256 -DSOLVER="\"$D/splitbeam.cpp\"" "$D/checksplit.cpp" -o "$D/checksplit"
"$D/checksplit"
