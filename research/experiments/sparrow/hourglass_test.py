from workshop import *
from duels import *
from pathlib import Path
import csv,statistics as st
names='initial period projection prior rotation swap sparse bath regular gate first attempt write screen walk history second whole overhead inspect roll depth'.split()
def collect(tag):
 meta={c['id']:c for c in json.load(open(b/'scree/manifest.json'))['cases']}
 full=[]
 for (_,p),rows in read([tag]).items():
  for a in rows:
   if not a.startswith('hourglass'):continue
   g=(b/tag/(p+'_'+a+'.log')).read_text().splitlines()
   t,=[s.split()[1:]for s in g if s.startswith('runtime ')]
   iters,acc=map(int,t[:2]);seconds,start=map(float,t[2:])
   m=meta[p];assert int(rows[a]['budget'])==m['budget']
   r=dict(case=p,program=a,time=seconds,start=start,iters=iters,accepted=acc,vertices=m['n'],arcs=m['arcs'],mobility=m['mean_span']/m['n'])
   values={}
   for line in g:
    if not line.startswith('hour '):continue
    h,k,*z=map(int,line.split()[1:])
    assert len(z)==5 and(h,k)not in values
    values[h,k]=z
   for i in range(8):
    for j,n in enumerate(names):
     dt,total,sample,charged,positive=values.get((i,j),[0]*5)
     full.append(dict(**r,stage=i,unit=n,dt=dt,total=total,sample=sample,charged=charged,positive=positive))
   nr=sum(v[1]for (h,k),v in values.items()if names[k]=='whole')
   assert nr==iters>0
 with open(d/(tag+'_raw.csv'),'x')as f:
  w=csv.DictWriter(f,list(full[0]));w.writeheader();w.writerows(full)
 return full
def report_all(group):
 data=defaultdict(lambda:defaultdict(lambda:[0]*5))
 for r in group:
  q=data[r['case']]
  q[None]=r
  a=q[r['unit']]
  for i,n in enumerate(('dt','total','sample','charged','positive')):a[i]+=r[n]
 def rate(r):return r[0]/max(1,r[2])
 def frac(q,n):
  c=q[n]
  return max(0.,rate(c)-rate(q['overhead']))*c[1]/(1e9*q[None]['time'])
 print('profiles',len(data),'million steps',round(sum(q[None]['iters']for q in data.values())/1e6,2),'setup ms',round(st.mean(1000*q[None]['start']for q in data.values()),1))
 print('        name   calls K  sample  adjusted ns   share %   median %   raw probes accepted')
 for n in names:
  a=[q[n]for q in data.values()]
  if not any(r[1]+r[3]for r in a):continue
  ns=[rate(q[n])-rate(q['overhead'])for q in data.values()if q[n][2]]
  m=[100*frac(q,n)for q in data.values()]
  print('%12s %9.3f %8d %10.2f %9.2f %9.2f %10d %8d'%(n,st.mean(c[1]for c in a)*.001,sum(c[2]for c in a),st.median(ns or [0]),st.mean(m),st.median(m),sum(r[3]for r in a),sum(r[4]for r in a)))
 print('Probes per accepted root, recursive calls per root',round(sum(q['gate'][3]for q in data.values())/max(1,sum(q['attempt'][4]for q in data.values())),1),round(sum(q['depth'][1]for q in data.values())/max(1,sum(q['attempt'][3]for q in data.values())),2))
def main():
 label='hourglassCoast'
 trial(label,'scree',0,['hourglass:1','hourglass:3'],1.15,229192)
 rows=collect(label)
 for j in [3,1]:
  batch=[t for t in rows if t['program']=='hourglass:'+str(j)]
  print('Measurement',j)
  report_all(batch)
  if j==3:
   for x in [0,1]:
    print('fewer than 1 arc per vertex',x==0)
    report_all([r for r in batch if (r['arcs']>=r['vertices'])==x])
if __name__=='__main__':main()
