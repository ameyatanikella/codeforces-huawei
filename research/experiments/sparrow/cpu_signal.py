"""Association of atypically short reported CPU times with scores.
Remove an intercept per version and per test. Jackknife uncertainty by
whole submissions and tests. This is exploratory, not a causal estimate."""
from pathlib import Path
import csv,math,statistics as st,sys
d=Path(__file__).parent
def collect(k):
 tags={};table=[]
 for line in (d/'runs.tsv').read_text().splitlines()[:k]:
  i,n,*_=line.split()
  records=list(csv.DictReader((d/(i+'.csv')).open()))
  assert list(map(lambda r:int(r['test']),records))==list(range(1,26))
  t=[int(r['time_ms'])for r in records];m=st.median(t)
  y=[float(r['points'])for r in records]
  tags[n]=[(u,y[j],math.log2(u/m))for j,u in enumerate(t)]
 assert len(tags)==k
 return tags
def center(a):
 grand=st.mean(map(st.mean,a));means=list(map(st.mean,zip(*a)))
 return [[v-st.mean(r)-m+grand for v,m in zip(r,means)]for r in a]
def stats(rows,log):
 x=center([[(min(0,z+.04) if log else -int(ms<=4500))for ms,v,z in r]for r in rows])
 y=center([[v for ms,v,z in r]for r in rows])
 xx=sum(u*u for row in x for u in row)
 xy=sum(u*v for xr,yr in zip(x,y)for u,v in zip(xr,yr))
 if xx<1e-9:return float('nan'),0.,0.
 beta=xy/xx
 z=[[u*(v-u*beta)for u,v in zip(xr,yr)]for xr,yr in zip(x,y)]
 def se(rows):
  a=list(map(sum,rows));return math.sqrt(sum(v*v for v in a)*len(a)/(len(a)-1))/xx
 return beta,se(z),se(zip(*z))
def run(k):
 t=collect(k)
 print('first last entries affected, events | per short event, per doubling in low tail | cluster SE by release, test')
 for a in [0,22,51,63,84]:
  rows=list(t.values())[a:];e=[sum(z[0]<=4500 for z in r)for r in rows]
  print(a+1,k,len(rows),sum(u>0 for u in e),sum(e),*['%.5f'%v for opt in [False,True]for v in stats(rows,opt)])
 u=[t[q]for q in list(t)[51:]]
 for name in ['kinglet','courser','sunbird','kagu']:
  if name not in t:continue
  a=sum(min(0,m[2]+.04)for m in t[name])
  print(name,'deficit log2 %.4f estimated association %.5f'%(a,a*stats(u,True)[0]))
if __name__=='__main__':run(int(sys.argv[1]))
