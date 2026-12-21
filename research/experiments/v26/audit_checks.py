from pathlib import Path
import csv
r=Path('archive.py')
s=r.read_text().replace('digest=[]','''for p in Path('/tmp/ic25/orders').glob('*.out'):
 if p.name.endswith(('_v20.out','_v25.out')):files['research/experiments/v26/prior/'+p.name]=p
assert sum('/prior/' in f for f in files)==50
digest=[]''')
r.write_text(s)
p=Path('replay.sh')
s=p.read_text().replace('python3 oracle.py','''python3 two.py
python3 census.py
"$CXX" -std=c++20 -O3 checkcuts.cpp -o "$BINDIR/cuts"
"$CXX" -std=c++20 -O3 checktwo.cpp -o "$BINDIR/double"
python3 oracle.py
python3 sumcuts.py''')
s=s.replace(' python3 fresh.py',''' cp census.csv "$BINDIR/a"
 cp paired_census.csv "$BINDIR/b"
 bash census.sh prior
 bash two.sh prior
 cmp census.csv "$BINDIR/a" && cmp paired_census.csv "$BINDIR/b"
 python3 fresh.py''')
p.write_text(s)
p=Path('census.py')
s=p.read_text().replace('alpha=t.invQG*.001','alpha=.001/max(1e-12,Qsum+t.G)').replace('if(!validOrder(p)||fullCost(p)>B)return 3;', 'if(!validOrder(p)||fullCost(p)>B)return 3;')
p.write_text(s)
p=Path('validation.sh')
s=p.read_text().replace('python3 oracle.py','''python3 two.py
python3 census.py
g++ -O3 -std=c++20 checkcuts.cpp -o "$BINDIR/cuts"
g++ -O3 -std=c++20 checktwo.cpp -o "$BINDIR/double"
python3 oracle.py''')
p.write_text(s)
