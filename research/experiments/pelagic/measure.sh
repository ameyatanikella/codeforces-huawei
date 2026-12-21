set -e
g++-16 -O3 -march=native -std=c++23 bin/pelagic/trace.cpp -o bin/pelagic/trace
for f in bin/stride/bay100/p{01,03,06,10,15,17,23,25}_s00*.in; do
 ROUTE_TL=2 bin/pelagic/trace < "$f" >bin/pelagic/trace.out 2>"bin/pelagic/$(basename "$f").log"
done
python3 - <<'PY'
from pathlib import Path
for file in sorted(Path('bin/pelagic').glob('p*.in.log')):
 a=[x.split() for x in file.read_text().splitlines()]
 print(file.name[:3],a[-2][1],*[round(float(a[-1][3])-float(a[i][3]),4) for i in [3,8,13,16,18]],'end temp',a[-2][6])
PY
