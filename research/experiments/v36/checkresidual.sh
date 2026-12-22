#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study" S=../../sources/former_names/solver_v27b.cpp
source low_power_check.sh
python3 builder.py atlas37
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
pre=h[:h.index('static void inspectSmall()')]
(D/'check_residual.cpp').write_text(pre+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+Path('../v37/check_residual.inc').read_text())
PY
fl=(-std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/atlas37.cpp\"")
g++ -O2 -march=native "${fl[@]}" "$D/check_residual.cpp" -o "$D/check_residual"
"$D/check_residual"
if [[ "${1:-}" == asan ]];then
 g++ -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all "${fl[@]}" "$D/check_residual.cpp" -o "$D/check_residual_asan"
 "$D/check_residual_asan"
fi
