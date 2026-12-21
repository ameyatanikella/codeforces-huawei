set -euo pipefail
bash build.sh forward
python3 - <<'PY'
from pathlib import Path
import os
D=Path(os.environ['D']);h=Path('audit36.cpp').read_text()
q=Path('checksplit.inc').read_text()
q=q.replace('unsigned seed=randomBits.next();','unsigned seed=randomBits.next();bool forward=((turn+r)&1);auto input=s.p;if(forward)swap(input[a],input[e-1]);')
q=q.replace('s.p[a+k]','input[a+k]').replace('s.p[e-1]','input[e-1]').replace('s.p[a]','input[a]')
q=q.replace('pressure,heat,seed,ans);','pressure,heat,seed,ans,forward);')
q=q.replace('  if(!chosen)continue;','  if(!chosen)continue;\n  assert(ans.forward==forward);')
q=q.replace('  ++ok;paid','  ++wins[forward];++ok;paid').replace('static SplitBeam probe;','static SplitBeam probe;\nstatic int wins[2]={};')
q=q.replace(' assert(ok>1200',' printf("Reverse %d forward %d\\n",wins[0],wins[1]);assert(wins[1]>500&&wins[0]>500);\n assert(ok>1200')
(D/'checkforward.cpp').write_text(h[:h.index('static void inspectSmall()')]+h[h.index('static bool precedence('):h.index('static void inspectMove(')]+q)
PY
g++ -O2 -march=native -std=c++20 -DPACKED_FIELDS -DSPLIT_CAP=256 -DSOLVER="\"$D/forward.cpp\"" "$D/checkforward.cpp" -o "$D/checkforward"
"$D/checkforward"
