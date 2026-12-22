"""Check that score fields and the files delivered correspond to one another."""
from pathlib import Path
import csv,hashlib
report=Path('../../results/analyses/v28_analysis.md').read_text()
for suffix in ['','b','c','d']:
 a='v28'+suffix
 p=Path('../../../versions/compact')/(a+'.cpp')
 h=hashlib.sha256(p.read_bytes()).hexdigest()
 assert h[:16]in report
 assert len(p.read_bytes())+p.read_bytes().count(b'\n')<65536
 assert str(f'{len(p.read_bytes()):,}') in report
 name='standard'+('_'+suffix if suffix else '')+'.csv'
 v=[x for x in csv.DictReader(open(name)) if x['arm']==a]
 assert len(v)==25 and all(x['valid']=='1'and float(x['time'])<5 for x in v)
 print(a,h,round(sum(float(x['points'])for x in v),8),max(float(x['time'])for x in v))
