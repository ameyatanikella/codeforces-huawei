from collections import defaultdict
from pathlib import Path
import csv,math,statistics as st,sys,random
def assess(fn,kind,seed=401):
 d=defaultdict(dict)
 for r in csv.DictReader(open(fn)):
  if kind!='all' and not r['family'].startswith(kind):continue
  assert r['valid']=='1'
  d[r['file']][r['arm']]=r
 n=len(d)
 assert all(len(v)==3 for v in d.values()) and n>0
 scopes={a:sum(float(x[a]['points']) for x in d.values())*25/n for a in ('v20','v21','v22')}
 def stats(v):
  C=[];D=[];scores=defaultdict(list)
  for f,x in sorted(d.items()):
   a,b=x['v22'],x[v]
   c=(int(b['cost'])-int(a['cost']))/int(a['B'])
   e=.002*(float(b['E'])-float(a['E']))
   p,t=float(a['points']),float(b['points'])
   D.append(p-t)
   grp=f.split('_')[1] if kind in ('proxy','other') else f
   scores[grp].append(p-t)
   C.append([math.log(p/t)-c-e,c,e,math.log(p/t)])
  vals=list(map(st.mean,scores.values()))
  se=25*st.stdev(vals)/len(vals)**.5
  wt=sum(v>1e-8 for v in D);lt=sum(v< -1e-8 for v in D)
  return dict(base=v,delta=25*st.mean(D),wins=wt,loss=lt,tie=n-wt-lt,se=se,low=25*st.mean(D)-2.064*se,high=25*st.mean(D)+2.064*se,**dict(zip(['gain','cost','risk','log'],[100*st.mean(k)for k in zip(*C)])))
 for h in ('v20','v21'):
  yield dict(group=kind if kind!='all' else Path(fn).stem,n=n,**scopes,**stats(h))
if __name__=='__main__':
 fn=sys.argv[1] if len(sys.argv)>1 else 'final.csv'
 L=[row for tag in ('proxy','other','shift','all')for row in assess(fn,tag)]
 if len(sys.argv)==1 and Path('full.csv').exists() and len(Path('full.csv').read_text().splitlines())==76:L.extend(assess('full.csv','all'))
 with open(Path(fn).stem+'-audit.csv','w')as f:
  w=csv.DictWriter(f,fieldnames=L[0].keys());w.writeheader();w.writerows(L)
 print(*L[0].keys())
 for r in L:print(*[round(x,3) if type(x)==float else x for x in r.values()])
