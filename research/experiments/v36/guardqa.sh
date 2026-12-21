set -eu
bash ubsan.sh shortclock
for std in c++17 c++20 c++23;do
 echo "Check $std"
 g++ -std="$std" -march=native -O3 -Wall -fsyntax-only "$D/guardpacked.cpp"
done
bash checkwin.sh guardpacked
python3 exact36.py shortqa v20 v27b v36 shortclock guardpacked guardpacked.mock
python3 - <<'PY'
import csv
rows=list(csv.DictReader(open('shortqa.csv')))
assert len(rows)==720
for i in range(120):
 z=[r['sha256']for r in rows if r['test']==str(i)and r['arm']in ['guardpacked','shortclock','guardpacked.mock']]
 assert len(z)==3 and len(set(z))==1
print('All three timing and assembly builds agree on tiny cases')
PY
