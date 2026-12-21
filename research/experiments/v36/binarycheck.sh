set -euo pipefail
bash build.sh binary
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
(D/'checkbinary.cpp').write_text(h[:h.index('static void inspectSmall()')]+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+Path('checkbinary.inc').read_text())
PY
g++ -O2 -march=native -std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/binary.cpp\"" "$D/checkbinary.cpp" -o "$D/checkbinary"
"$D/checkbinary"
