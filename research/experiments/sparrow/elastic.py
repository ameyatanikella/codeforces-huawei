"""Extra proposals in the timed comparison against equal proposal
counts for the same inputs and solvers. Report on a 25-input scale."""
from progress_results import *
def matrix(suffix):
 timed=collect(['observe'+t for t in suffix])
 fixed=collect(['equal'+t for t in suffix],'equal_')
 sizes={}
 for t in suffix:
  z=defaultdict(list)
  for r in csv.DictReader((d/('equal'+t+'.csv')).open()):
   if r['name'].startswith('equal_'):z[r['case']].append(float(r['time']))
  assert len(z)==25 and all(len(v)==63 for v in z.values())
  sizes[t]=[max(x)/min(x)for x in z.values()]
  print(t,'matched max/min time min median max',*[round(f(sizes[t]),3)for f in [min,st.median,max]])
 names=list(order0())[:63];data=[]
 for t in suffix:
  for case,a in sorted(timed['observe'+t].items()):
   b=fixed['equal'+t][case];assert set(a)==set(b)==set(names)
   data.append([[a[k][s]-b[k][s]for k in names]for s in ('steps','walk')])
 return data
def fit(rows,lo,hi):
 def center(v):
  m=sum(v)/(hi-lo)
  return [t-m for t in v]
 rows=[[center(a[lo:hi]),center(b[lo:hi])]for a,b in rows]
 n=hi-lo;m=len(rows)
 sx=[sum(col)for col in zip(*(x for x,y in rows))]
 sy=[sum(col)for col in zip(*(y for x,y in rows))]
 xx=sum(cross(x,x)for x,y in rows);xy=sum(cross(x,y)for x,y in rows)
 def slope(both,drop=None):
  A=xx;B=xy;X=sx;Y=sy;l=m
  if drop is not None:
   x,y=rows[drop]
   A-=cross(x,x);B-=cross(x,y);l-=1
   X=[u-v for u,v in zip(sx,x)];Y=[u-v for u,v in zip(sy,y)]
  if both:A-=cross(X,X)/l;B-=cross(X,Y)/l
  return math.log(2)*B/A
 def show(both):
  val=slope(both)
  loo=[slope(both,t)for t in range(m)]
  return val,st.stdev(loo)*(m-1)/math.sqrt(m),min(loo),max(loo)
 y=list(order0().values())[lo:hi]
 mu=st.mean(sx)
 r=corr(sx,y);wins,all0=concord(sx,y)
 print('%d-%d on %d cases. speed r %+.3f %d/%d. Per doubling, SE, leave out one input'%(lo+1,hi,m,r,wins,all0))
 for both in (False,True):print('  %-14s %+.4f %.4f [%+.3f,%+.3f]'%tuple(['cases+versions' if both else 'cases']+list(show(both))))
def analyze(suffix):
 data=matrix(suffix)
 for lo,hi in [(0,63),(22,63),(22,51),(51,63)]:
  fit(data,lo,hi)
  if len(suffix)==2:
   fit(data[:25],lo,hi);fit(data[25:],lo,hi)
if __name__=='__main__':analyze(sys.argv[1:]or['L','M'])
