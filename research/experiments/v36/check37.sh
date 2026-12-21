#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
export D="$(cd ../../.. && pwd)/bin/v36_study"
source low_power_check.sh
arm=${1:-match37}
python3 builder.py "$arm"
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
pre=h[:h.index('static void inspectSmall()')].replace(' N=n;lo.resize(n);',' for(int i=0;i<n;i++)fill_n(contacts.extra[i],n,0.);\n N=n;lo.resize(n);')
(D/'check37.cpp').write_text(pre+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+Path('../v37/check_contacts.inc').read_text())
PY
fl=(-std=c++20 -DPACKED_FIELDS -DSOLVER="\"$D/$arm.cpp\"")
g++ -O2 -march=native "${fl[@]}" "$D/check37.cpp" -o "$D/check37"
"$D/check37"
if [[ "${2:-}" == asan ]];then
 g++ -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all "${fl[@]}" "$D/check37.cpp" -o "$D/check37_asan"
 "$D/check37_asan"
fi
