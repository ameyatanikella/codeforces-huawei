import re,csv,statistics as st,hashlib,json
from pathlib import Path
from decimal import Decimal as E
from collections import defaultdict,Counter
d=Path(__file__).resolve().parent
ledger=defaultdict(list)
for r in csv.DictReader(Path('research/results/official_results.csv').open()):ledger[r['version']].append(r)
assert len(ledger['v39b_g23'])==25
assert [{k:v for k,v in a.items() if k!='version'}for a in ledger['v39b_g23']]==list(csv.DictReader((d.parent/'quarry/user39b.csv').open()))
for label in ['v38_original_g23','v39b_g23']:
 rows=ledger[label]; vals=[E(r['points']) for r in rows]
 print(label,sum(vals),sum(x.quantize(E('.001'))for x in vals),max(int(r['time_ms']) for r in rows),'ms',max(int(r['mem_mb'])for r in rows),'MB')
 if label=='v38_original_g23':ref=vals
 else:
  diff=[x-y for x,y in zip(vals,ref)]
  print('delta',sum(diff),'SE',st.stdev(diff)*5,'wins',sum(x>0 for x in diff),'losses',sum(x<0 for x in diff))
  print('Test 13 gap to v47',E(ledger['v47_g23'][12]['points'])-vals[12])
sets={}
for v in ['v39b','v39c']:
 profiles={}
 for s in (d/('probe'+v+'.log')).read_text().splitlines():
  if ' ' not in s:batch=s;continue
  name=s.split()[0]
  w=re.search('width=(\\d+)',s)
  if not w:continue
  scores=re.findall(r'best=([.0-9]+)',s)
  profiles[batch+'/'+name]=(int(w.group(1)),scores[-1] if scores else '-',s.count('*'))
 sets[v]=profiles
a,b=sets.values()
assert a.keys()==b.keys() and all(a[i][0]==b[i][0] for i in b)
p13=[k for k in a if '/p13_' in k]
print('modeled p13',len(p13),[b[i][0] for i in p13],sum(b[i][1]==a[i][1] for i in p13),'equal')
print('newly covered cases')
for k in a:
 if 20<a[k][0]<=26:print(k,b[k])
root=Path('bin/cf_local/runs/window39c100')
tab=defaultdict(dict)
rows=list(csv.DictReader((root/'scores.csv').open()))
for r in rows:
 assert r['status']=='OK' and r['valid']=='1' and r['arm'] not in tab[r['file']]
 tab[r['file']][r['arm']]=float(r['points'])
assert len(rows)==500 and len(tab)==100
for arm in json.loads((root/'plan.json').read_text())['arms']:
 payload=(Path('versions/compact/v39c_width26.cpp') if arm['name']=='v39c' else Path(arm['source'])).read_bytes()
 if arm['name']=='v39b' and len(payload)==65122:payload=payload.replace(b'  ',b' ',1)
 assert arm['source_sha']==hashlib.sha256(payload).hexdigest()
for name in ['v39c','v39b','v36d']:
 def diff(t):return t[name]-(t['repeat38']+t['v38_original'])/2
 delta=[diff(t)for t in tab.values()]
 print(name,'25-case difference %.6f SE %.6f'%(25*st.mean(delta),2.5*st.stdev(delta)))
for k,sub in [('all',list(tab)),('newly covered',[f for f in tab if 20<a['s1217a/'+f][0]<=26]),('p13',[f for f in tab if f.startswith('p13')]),('unchanged width exclusion',[f for f in tab if a['s1217a/'+f][0]>26])]:
 ds=[tab[i]['v39c']-tab[i]['v39b'] for i in sub]
 print('v39c minus v39b',k,len(ds),'total',round(sum(ds),7),'W/L/T',sum(x>0 for x in ds),sum(x<0 for x in ds),sum(x==0 for x in ds))
 if len(sub)<=8:
  for i in sub:print(' ',i,tab[i]['v39b'],tab[i]['v39c'])
