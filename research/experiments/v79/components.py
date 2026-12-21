"""Split point changes exactly using a logarithmic mean of paired scores."""
from pathlib import Path
import sys, csv, math, statistics as st, collections
root=Path('bin')/sys.argv[1]
data=collections.defaultdict(dict)
for row in csv.DictReader((root/'scores.csv').open()):
 data[row['file']][row['arm']]=float(row['points'])
results=collections.defaultdict(list)
for f,g in data.items():
 if len(g)!=5: continue
 raw=(Path('bin/cf_local/cases/s1217a')/(f+'.in')).read_bytes().split()
 n,L,B=map(int,raw[:3])
 q,o,p,r=zip(*[(float(a),int(b),int(c),int(d)) for a,b,c,d in zip(*[raw[3+i:3+n*4:4] for i in range(4)])])
 def components(arm):
  order=[int(x)-1 for x in (root/(arm+'_'+f+'.out')).read_text().split()]
  assert sorted(order)==list(range(n))
  c=0;l=L
  for a in order:c+=p[a]*l+r[a]*o[a];l+=o[a]
  def links(j):return sum(float(raw[3+4*n+j*n*n+a*n+b]) for a,b in zip(order,order[1:]))
  t=(math.log((sum(q)+links(0))/(sum(q)+100*(n-1))),-c/B,-.002*links(1))
  assert abs(100*math.exp(sum(t))-g[arm])<1e-7
  return t
 parts={a:components(a) for a in g}
 for a in ['recent','zone','ctrl']:
  v=[0.,0.,0.]
  for b in ('base','repeat'):
   m=(g[a]-g[b])/math.log(g[a]/g[b]) if abs(g[a]-g[b])>1e-8 else g[a]
   for j in range(3):v[j]+=.5*m*(parts[a][j]-parts[b][j])
  results[a].append((f,*v,sum(v)))
print('| Method | Cases | Gain | Cost | Risk | Total per 25 | SE | Worst profile mean |')
print('|---|---:|---:|---:|---:|---:|---:|---|')
for a,rows in results.items():
 worst=min((st.mean(x[-1] for x in rows if x[0][:3]==k),k) for k in set(x[0][:3] for x in rows))
 print('|',a,'|',len(rows),'|',' | '.join('%+.4f'%(25*st.mean(x[j] for x in rows)) for j in range(1,5)),'| %.4f | %s %+.4f |'%(25*st.stdev(x[-1] for x in rows)/len(rows)**.5,worst[1],worst[0]))
