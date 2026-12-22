from pathlib import Path
import csv
def check(n,count):
 a=list(csv.DictReader(open(n+'.csv')))
 assert all(x['valid']=='1'for x in a) and len(a)==count,(n,len(a))
 print(n,len(a),'valid')
for n in range(1,17):
 a=list(csv.DictReader(open('s%d.csv'%n)))
 assert all(x['valid']=='1'for x in a)
print('development checks OK')
for n,k in [('compiler',160),('speed',330),('confirm',510),('fast',280),('standard',75),('standardfast',75),('smoke',60),('smokefast',60),('mechanism',105)]:
 check(n,k)
for n in ['','b']:
 p=Path('../../../versions/compact/v27'+n+'.cpp')
 assert p.read_bytes()==Path('compact'+('_b' if n else '')+'.cpp').read_bytes()
 assert p.stat().st_size+p.read_bytes().count(b'\n')<=65536
print('release copies and size OK')
