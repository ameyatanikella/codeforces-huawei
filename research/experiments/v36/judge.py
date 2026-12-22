from pathlib import Path
import csv, decimal, statistics as st, collections, json, math, random
D=decimal.Decimal
fn=Path('../../results/official_results.csv')
def get():
 t=collections.defaultdict(dict)
 for r in csv.DictReader(fn.open()):
  t[r['version']][int(r['test'])]=(D(r['points']),int(r['time_ms']),int(r['mem_mb']))
 return t
data=get()
rows=[['v35b']+s.split() for s in Path('posted.txt').read_text().splitlines()]
assert [int(x[1])for x in rows]==list(range(1,26))
if not data.get('v35b'):
 with fn.open('a',newline='') as f:csv.writer(f).writerows(rows)
data=get()
assert all(data[a][int(k)]==(D(p),int(t),int(m))for a,k,t,m,p in rows)
ids=list(range(1,26)); v=data['v35b']; b=data['v27b']
sizes=json.load(open('../research_shadow/targets.json'))
gain={k:v[k][0]-b[k][0] for k in ids}
def total(x,keys=ids):return sum(data[x][i][0]for i in keys)
def summary(keys):
 q=[float(gain[k])for k in keys]
 return [len(keys),sum(gain[k] for k in keys),*(sum((z>0)-(z<0)==t for z in q)for t in (1,-1,0)),round(st.median(q),5)]
prior=list(data)[:list(data).index("v35b")+1]
latest=[k for k in prior if len(data[k])==25][-10:]
slow=[k for k in ids if v[k][1]<3000]
big=[k for k in ids if sizes[str(k)]['N']==497]
loo=[k for k in ids if all(data[f][k][0]<b[k][0] for f in latest[:-1])]
print('v35b',total('v35b'),'v27b',total('v27b'),'v26b',total('v26b'),'delta 26b',total('v35b')-total('v26b'))
print('count, delta, W L T median')
for title,keys in [('all',ids),('under3s',slow),('rest',[i for i in ids if i not in slow]),('N497',big),('all prior 9 losses',loo),('remainder',[i for i in ids if i not in loo])]:
 print(title,summary(keys),keys if len(keys)<7 else '')
g=[float(gain[i])for i in ids];t=[v[i][1]for i in ids]
print('SE',5*st.stdev(g),'corr with ms',round(st.correlation(g,t),4),'avg/max ms',st.mean(t),max(t),'max MB',max(z[2]for z in v.values()))
print('worst and best',sorted(gain.items(),key=lambda x:x[1])[:5],sorted(gain.items(),key=lambda x:-x[1])[:4])
print('gap',914-total('v27b'),'best of any',sum(max(data[x][i][0]for x in prior if i in data[x])for i in ids))
local=collections.defaultdict(dict)
for r in csv.DictReader(open('../v35/margin.csv')):
 local[int(r['file'].split('_')[1])][r['arm']]=D(r['points'])
fresh=collections.defaultdict(dict)
for r in csv.DictReader(open('../v35/confirm_b.csv')):
 fresh[r['file']][r['arm']]=D(r['points'])
def delta(r):return r['v35b']-r['v27b']
l={k:delta(local[k]) for k in ids}
f={k:sum(delta(r) for a,r in fresh.items() if int(a.split('_')[1])==k)/4 for k in ids}
for name,C in [('standard',l),('fresh',f),('zero',{k:D(0) for k in ids})]:
 a=[float(C[k]) for k in ids]
 print(name,'sum',sum(C.values()),'MAE',round(st.mean(abs(x-y) for x,y in zip(g,a)),6),'corr',round(st.correlation(g,a),3)if any(a)else '-','sign agreement excluding ties',sum(x*y>0 for x,y in zip(g,a)),'/',sum(x*y!=0 for x,y in zip(g,a)))
with open('../../results/scorecards/v35b_official.csv','w',newline='') as o:
 out=csv.writer(o);out.writerow('test v35b v27b delta_v27b time_ms mem_mb v26b delta_v26b estimated_n local_standard_delta four_fresh_mean_delta'.split())
 for k in ids:out.writerow([k,v[k][0],b[k][0],gain[k],v[k][1],v[k][2],data['v26b'][k][0],v[k][0]-data['v26b'][k][0],sizes[str(k)]['N'],l[k],f[k]])
