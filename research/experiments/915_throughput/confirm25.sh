set -e
while [ ! -f paths25r.csv ] || [ "$(wc -l < paths25r.csv)" -lt 225 ]; do sleep 2;done
a=$(python3 - <<'PY'
from stats24 import read
d=read('paths25r')
assert len(d)==28
print(max(['1','2','4','8','3','12'],key=lambda a:sum(v[a][0] for v in d.values())))
PY
)
echo Selected "$a"
python3 gen25.py paths25fresh 948712 6 02,04,06,08,10,11,17
python3 runpaths25.py paths25check paths25fresh 02,04,06,08,10,11,17 2 base,$a 2
python3 paired25.py paths25check "$a"
