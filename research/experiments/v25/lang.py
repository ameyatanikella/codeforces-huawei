from pathlib import Path
from collections import defaultdict
import os,sys,csv,statistics as st,hashlib,subprocess,math
rows=defaultdict(dict)
b=Path(os.environ['BINDIR']);orders=b/'orders' if len(sys.argv)==1 else Path(sys.argv[1])
for r in csv.DictReader(open('language.csv')):
 assert not r['log'] and r['valid']=='1' and r['exit']=='0'
 rows[r['file']][r['arm']]=r
assert len(rows)==25 and all(len(t)==4 for t in rows.values())
for f,r in rows.items():
 a=r['legacy24'];o=orders/(Path(f).stem+'_legacy24.out')
 assert hashlib.sha256(o.read_bytes()).hexdigest()==a['sha256_order']
 t=subprocess.check_output([b/'score',Path('../research_v20/bench_shadow_holdout')/f,o],text=True)
 d=dict(s.split(': ',1) for s in t.splitlines())
 assert d['valid']=='yes' and d['points']==a['points'] and d['cost']==a['cost']+' / '+a['B'] and d['risk']==a['E'] and d['gain']==a['G']
delta=[float(z['v24']['points'])-float(z['legacy24']['points'])for z in rows.values()]
print('v24 local C++23 minus C++20',round(sum(delta),9),'SE',round(5*st.stdev(delta),5),'W L T',sum(x>0 for x in delta),sum(x<0 for x in delta),sum(x==0 for x in delta))
