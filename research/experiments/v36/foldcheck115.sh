set -euo pipefail
source low_power_check.sh
bash build.sh foldback
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
(D/'checkfold.cpp').write_text(h[:h.index('static void inspectSmall()')]+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+Path('checkfold.inc').read_text())
PY
flags=(-std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/foldback.cpp\"")
g++ -O3 -march=native "${flags[@]}" "$D/checkfold.cpp" -o "$D/checkfold"
"$D/checkfold"
if [[ "${1:-}" = asan ]];then
 g++ -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all "${flags[@]}" "$D/checkfold.cpp" -o "$D/checkfold_s"
 "$D/checkfold_s"
fi
