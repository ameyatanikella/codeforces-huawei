from pathlib import Path
import csv,hashlib
from decimal import Decimal
for path,num in [('standard.csv',75),('confirm.csv',510),('isolate.csv',400),('wide.csv',300),('smoke.csv',60)]:
 data=list(csv.DictReader(open(path)))
 assert len(data)==num and all(int(r['valid']) and not r['log']for r in data),path
 print(path,num,'ok')
assert all(r['under_5s']=='1' for r in csv.DictReader(open('standard.csv')))
x=Path('../../../versions/compact/v24.cpp').read_bytes()
assert x==Path('compact.cpp').read_bytes() and len(x)+x.count(b'\n')<=65536
assert Path('../../sources/former_names/solver_v24.cpp').read_bytes()==Path('release.cpp').read_bytes()
assert Path('../../../versions/compact/v20.cpp').read_bytes()==Path('../../../v20.cpp').read_bytes()
print(len(x),x.count(b'\n'),hashlib.sha256(x).hexdigest())
v=[r for r in csv.DictReader(open('../../results/official_results.csv')) if r['version']=='v23']
assert len(v)==25 and sum(Decimal(i['points'])for i in v)==Decimal('909.9866355449')
print('judge total ok')
