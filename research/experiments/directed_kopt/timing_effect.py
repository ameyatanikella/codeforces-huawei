"""Within-version and within-judge-case performance vs recorded CPU time.
This is a descriptive association, with one cluster per submitted binary.
"""
from common import *
from collections import defaultdict
def rows():
 raw=defaultdict(dict)
 for r in csv.DictReader(open('research/results/official_results.csv')):
  t=int(r['test']);a=r['version']
  raw[a][t]=(float(r['points']),int(r['time_ms']))
 return {n:[r[i+1]for i in range(25)]for n,r in raw.items()if len(r)==25 and min(v[0]for v in r.values())>0}
def analyze(d,name):
 print(name,len(d))
 if not d:return
 def center(q):
  mu=[st.mean(x)for x in zip(*q)]
  return [[v-u-st.mean(s)+st.mean(mu)for u,v in zip(mu,s)]for s in q]
 pts=[[x[0]for x in line]for line in d.values()]
 times=[[x[1]for x in line]for line in d.values()]
 y=center(pts)
 for name,x in [('below4.6',[[int(t<4600) for t in line]for line in times]),('below4.3',[[int(t<4300)for t in line]for line in times]),('vs 4.7s',[[(t-4700)/1000 for t in line]for line in times])]:
  X=center(x)
  denom=sum(e*e for row in X for e in row)
  if denom<1e-9:continue
  b=sum(v*w for vs,ws in zip(X,y)for v,w in zip(vs,ws))/denom
  se=math.sqrt(sum(sum(u*(v-b*u)for u,v in zip(p,q))**2 for p,q in zip(X,y)))/denom
  print(name,'n',sum(sum(q)for q in x)if 'below'in name else len(x)*25,'delta per affected case %+.5f +/- %.5f'%(b,se))
def summary():
 d=rows()
 analyze({n:r for n,r in d.items() if n.startswith('pathlk')},'P')
 analyze({n:r for n,r in d.items() if n.endswith('_g23')and 4625<=st.median(t for _,t in r)<=4810 and sum(v for v,t in r)>912},'recent')
if __name__=='__main__':summary()
