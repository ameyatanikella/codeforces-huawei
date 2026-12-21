from collections import defaultdict
import statistics as st,csv,sys,json,hashlib
from pathlib import Path
d=Path(__file__).parent
root=Path('bin/freeprefix')
def summarize(v,scale=1):
 return 'n=%d mean=%+.5f SE=%.5f w/l/t=%d/%d/%d'%(len(v),scale*st.mean(v),scale*st.stdev(v)/len(v)**.5,sum(x>0 for x in v),sum(x<0 for x in v),sum(x==0 for x in v))
def read(r):
 table=defaultdict(dict)
 for row in csv.DictReader(r.open()):
  t=table[row['file']]
  assert row['arm'] not in t
  assert row.get('status','OK')=='OK' and float(row['points'])>0
  t[row['arm']]=float(row['points'])
 assert len({tuple(sorted(z)) for z in table.values()})==1
 return table
pilots=0
for name,arm in [('pilot','plain'),('priced','soon'),('walk','weak'),('exchange','swap'),('balance','large'),('trade','share'),('price','mixed'),('balance2','long')]:
 t=read(root/name/'scores.csv')
 assert len(t)==12
 pilots+=sum(map(len,t.values()))
 delta=[z[arm]-.5*(z['v38']+z['repeat']) for z in t.values()]
 print(name,arm,summarize(delta))
print(pilots,'valid outputs incl controls')
if 'pilots' in sys.argv:quit()
folder=Path('bin/cf_local/runs/reservoir100')
table=read(folder/'scores.csv')
assert len(table)==100
for arm in json.loads((folder/'plan.json').read_text())['arms']:
 payload=Path(arm['source']).read_bytes()
 assert arm['source_sha']==hashlib.sha256(payload).hexdigest()
 if arm['name']=='reservoir':
  assert arm['source_sha']==(d/'reservoir.lock').read_text().strip()
for arm in ('reservoir','v39b','v36d'):
 print(arm,'vs v38 mean',summarize([z[arm]-.5*(z['v38_original']+z['repeat38'])for z in table.values()],25))
for comp in ('v39b','v36d','v38_original','repeat38'):
 print('reservoir vs',comp,summarize([z['reservoir']-z[comp] for z in table.values()],25))
for name,pred in [('wide',lambda f:f[:3] in ('p03','p10','p23')),('other',lambda f:f[:3] not in ('p03','p10','p23'))]:
 print(name,'per instance',summarize([z['reservoir']-.5*(z['v38_original']+z['repeat38']) for f,z in table.items() if pred(f)]))
vals=sorted((st.mean(z['reservoir']-.5*(z['v38_original']+z['repeat38'])for f,z in table.items() if f[:3]==p),p)for p in sorted({f[:3] for f in table}))
print('profile means',' '.join('%s=%+.5f'%(p,x)for x,p in vals))
