"""Aggregate independent siblings and report on the same scale as the 25-case contest."""
import csv,random,statistics,collections,sys,math,json
from pathlib import Path
root=Path('research/results/v44')
B=Path('bin/v44_study')
names={
 'thermal':['bath1:5','bath2:4','fresh2study:4','idle_second:4'],
 'receiver':['ripple1:5','ripple2:4','fresh2study:3','idle_second:3'],
 'thaw':['bath2:8','fresh2study:5','idle_second:5'],
 'quint':['penta1:4','fresh2study:6','idle_second:6'],
 'quintLite':['penta1:6','fresh2study:7','idle_second:7'],
 'quintHead':['fresh2study:8','idle_second:8']}
def get(tag,k):
 j=json.load((B/tag/'manifest.json').open());key=j['arms'][int(k)]
 rows=collections.defaultdict(dict)
 for r in csv.DictReader((root/(tag+'.csv')).open()):
  if r['arm'] in ('v38_original','repeat','v36d',key):rows[r['name']][r['arm']]=r
 out=[]
 for name,d in rows.items():
  if len(d)<4:continue
  assert all(t['status']=='OK'for t in d.values())
  x=d[key];y,z=d['v38_original'],d['repeat']
  def f(t,k='score'):return float(t[k])
  v=f(x)-(f(y)+f(z))*.5
  cost=risk=0
  for old in y,z:
   mult=.5*(f(x)-f(old))/math.log(f(x)/f(old))if f(x)!=f(old) else .5*f(x)
   cost+=mult*(f(old,'cost')-f(x,'cost'))
   risk+=.002*mult*(f(old,'risk')-f(x,'risk'))
  out.append((int(x['profile']),v,f(x)-f(d['v36d']),v-cost-risk,cost,risk,(f(y)-f(z))/2))
 return out,len(j['inputs'])
def show(name,t):
 means=[25*statistics.mean(v)for v in list(zip(*t))[1:]]
 effects=collections.defaultdict(list)
 for u,v,*_ in t:effects[u].append(v)
 xs=[statistics.mean(v)for v in effects.values()]
 rng=random.Random(77441143)
 samples=sorted(sum(rng.choices(xs,k=len(xs)))*25/len(xs)for i in range(3999))
 print(name,len(t),*(f'{x:+.4f}' for x in [means[0],samples[99],samples[-100],*means[1:]]),sum(r[1]>1e-8 for r in t),sum(r[1]<-1e-8 for r in t))
def main():
 print('arm inputs v38 CI95_lo hi v36d quality cost risk first-half-diff win loss')
 for name,tags in names.items():
  t=[]
  for v in tags:
   tag,k=v.split(':')
   if not(root/(tag+'.csv')).exists():continue
   u,n=get(tag,k)
   if len(u)!=n:continue
   if tag=='idle_second':continue
   t+=u
  if t:show(name,t)
if __name__=='__main__':main()
