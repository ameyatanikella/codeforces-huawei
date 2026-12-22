"""Separate the spread across solvers from the level of the score.
Use every generator row once. The official and local columns are different
instances. Individual case numbers are never used as model inputs."""
from reliability import *
from external_replay import arm
from scale_check import write_table
def tables():
 A=matrix();e=entries()
 x,meta=inputs()
 loc={p:g for (_,p),g in x.items()}
 fields=sorted(loc)
 review=read(['externalBay'])
 for (_,p),g in review.items():
  assert int(g['dunlin_min']['budget'])==meta[p]['budget']
  for n in e:loc[p][arm(n)]=g[arm(n)]
 obs={};gen={}
 for n in dev+val+end+list(e):
  obs[n]=A[e[n]['tag']if n in e else n+'_g23']
  gen[n]=[float(loc[p][arm(n) if n in e else source(n)]['points'])for p in fields]
  assert all(w>0 for w in gen[n]+obs[n])
 return obs,gen,[meta[p]for p in fields],list(e)
def profile(samples,rows):
 a=[samples[n]for n in rows]
 spreads=[st.variance(q)for q in zip(*a)]
 ix=sorted(range(25),key=lambda i:spreads[i],reverse=True)
 w=sum(spreads);trials=[sum(line)for line in a]
 q=sorted(spreads,reverse=True)
 return dict(n=len(rows),total=st.mean(trials),spread=st.stdev(trials),independent=math.sqrt(w),effective=w*w/sum(p*p for p in spreads),top2=sum(q[:2])/w,median=math.sqrt(q[12]),sd1=math.sqrt(q[0]),sd2=math.sqrt(q[1]),sd3=math.sqrt(q[2])),ix
def review():
 A,G,M,extra=tables()
 out=[];description=[]
 for t,coh in [('dev',dev),('val',val),('end',end),('late',val+end),('extra',extra),('all',list(A))]:
  profiles={}
  for k,tab in [('judge',A),('generated',G)]:
   r,ix=profile(tab,coh);out.append(dict(split=t,target=k,**r))
   print(t,k,*(round(v,3)for v in r.values()))
   if k=='generated' and t=='all':
    for j in ix:
     p=M[j]
     y=[G[x][j]for x in coh]
     description.append(dict(name=p['id'],n=p['n'],arcs=p['arcs'],span=p['mean_span']/p['n'],mean=st.mean(y),sd=st.stdev(y)))
 write_table('seastate_cases.csv',description)
 write_table('seastate_summary.csv',out)
if __name__=='__main__':review()
