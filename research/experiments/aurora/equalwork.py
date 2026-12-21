import csv,sys,statistics as st
from pathlib import Path
from collections import defaultdict
p=Path(__file__).parent
for tag in sys.argv[1:]:
 a=defaultdict(dict);t=defaultdict(dict)
 for r in csv.DictReader((p/(tag+'.csv')).open()):
  f,i,k=r['case'],int(r['seed']),r['arm']
  name=Path('bin/stride')/tag/f'{f}_{i}_{k}.out'
  assert 0<=int(r['cost'])<=int(r['budget'])
  a[f,i][k]=name.read_bytes()
  h=name.with_suffix('.log').read_text().split()
  t[f,i][k]=float(h[0] if h else r['time'])
 assert len(a)==200
 for k in list(a.values())[0]:
  mism=sum(v[k]!=v['base']for v in a.values())
  r=[z[k]/z['base']for z in t.values()]
  print(tag,k,'different',mism,'relative time mean med overall',round(st.mean(r),4),round(st.median(r),4),round(sum(v[k]for v in t.values())/sum(v['base']for v in t.values()),4))
