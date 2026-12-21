"""Compare groups of synthetic instances against aggregate historical changes.
No test index, score or case label from the judge enters any solver.
"""
from panel import *
from officialcomp import cases as official
from compare import fingerprint
tags='time1 time2ok vac1 crossing1 price1 pulse1 sprout1ok north1 arctic1 front16 pilot17 confirm19 rail22'.split()
def summary(x):
 # Representative score and dispersion, estimate by repeats on identical input
 pts,delta,base,sd,sd0,zero,high,big=list(zip(*x))
 w=lambda y:round(st.mean(y),3)
 return [len(x),w(pts),round(st.stdev(pts),2),w(delta),w(base),round(5*st.mean(sd)**.5,3),round(5*st.mean(sd0)**.5,3),w(zero),w(high),w(big)]
def row(A,X,D):
 a,b,d=map(st.mean,(A,X,D))
 return a,(a-b)*25,(a-d)*25,st.variance(A),st.variance(X),int(st.pstdev(A)<1.e-8),int(a>=40),int(a-b>.05)
def hist():
 return [row(*([float(official[k][i])for k in sub.split()] for sub in ['kagu kagu_repeat402987961','v38_original v38_original_g23_r2 v38_original_g23_r3','v36d v36d_g20']))for i in range(1,26)]
def groups(tags=tags):
 done=set()
 for t in tags:
  for c,v in read(t).items():
   if not all(k in v for k in BASE):continue
   tl=float(v['kagu']['tl'])
   if not tl==float(v['v38_original']['tl']):continue
   try:dat=fingerprint(c,v['kagu'])
   except (StopIteration,KeyError):continue
   a=lambda *k:[float(v[m]['points'])for m in k]
   r=row(a('kagu','kagu:r'),a('v38_original','v38_original:r'),a('v36d'))
   if (c,t)in done:continue
   done.add((c,t))
   yield t,c,tl,r,dat,v
def basic():
 print('casegroup  n mean sd vs38 vs36 KaguSD v38SD ties >40 >.05')
 print('official',*summary(hist()))
 by=defaultdict(list)
 for t,c,tl,r,dat,v in groups():
  tag=(c.split('/')[0]+'@'+str(tl)) if 'family'in sys.argv else t
  by[tag].append(r)
 for k,g in by.items():
  if len(g)>2:print(k,*summary(g))
if __name__=='__main__':basic()
