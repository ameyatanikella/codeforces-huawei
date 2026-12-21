set -euo pipefail
bash build.sh corridor
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
(D/'checkcorridor.cpp').write_text(h[:h.index('static void inspectSmall()')]+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+Path('checkcorridor.inc').read_text())
PY
g++ -O2 -march=native -std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/corridor.cpp\"" "$D/checkcorridor.cpp" -o "$D/checkcorridor"
"$D/checkcorridor"
