set -eu
export BINDIR=/tmp/ic26
python3 b10.py
g++ -std=c++20 -O3 -march=native -Wall lab.cpp -o "$BINDIR"/lab
for v in v20 v25 lab;do "$BINDIR/$v" <../../tests/ex/ex1.in > "$BINDIR"/check;done
arms='v20,v25,lab,lab:MERIT=.65:WR=.92:DP=7,lab:MERIT=.72:WR=.98:DP=9:PR=1.2:LIM=1:STA=.55:BO=1.65,lab:ALT=1:WR=.9:DP=7,lab:WR=0:PR=0:LIM=0,lab:LOOP=0'
LOG=1 python3 bench.py s10.csv 1.7 "$arms" 72959 $(python3 - <<'PY'
import sys
sys.argv=['x','271']
exec(open('cases.py').read().split('L=[]')[0])
L=pick(36,'proxy*/*.in')+pick(24,'world25/*/*.in')+pick(12,'axes25255/*/*.in')
r.shuffle(L)
print(' '.join(map(str,L)))
PY
)
python3 screen.py s10.csv
