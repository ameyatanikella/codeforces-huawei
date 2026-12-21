import sys,os,csv,collections as co,concurrent.futures as cf,subprocess,statistics as st
from pathlib import Path
D=Path(os.environ['D']);name,mode,*others=sys.argv[1:]
target=co.defaultdict(list);sources=[]
for label in [name]+others:
 for r in csv.DictReader(open(label+'.csv')):
  if r['valid']!='1' or '_N'not in r['file']or int(r['file'].split('_N')[1])<180:continue
  k=r['file'];a=r['arm'];p=D/label/(k+'_'+a+'.out')
  if label==name and a.startswith(mode):
   assert p.with_suffix('.bin').is_file(),p
   sources.append((p,k))
  else:target[k].append((float(r['points']),p))
def make(j):
 p,k=j
 inp=D/k.split('_')[0]/(k+'.in');other=[y for x,y in sorted(target[k],reverse=True)][:3]
 return k,subprocess.check_output([D/'coverage',p.with_suffix('.bin'),p,*other],stdin=inp.open('rb'),text=True)
print('files',len(sources),'count fractions M24 d5 in5 OR BOTH moved>5 missed both>8 seen hist long unknownboth link(token)w(token)unseen')
g=co.defaultdict(list)
with cf.ThreadPoolExecutor(6)as ex, open(name+'.links','w')as f:
 for k,v in ex.map(make,sources):
  for l in v.splitlines():
   print(k,l,file=f)
   i,t,u,z,a,b,e,du,dv,di,dj,d,h,m,x,y,tax=map(float,l.split())
   unseen=a==0 and h==0
   g[i,t>0].append([a>0,0<b<=5,0<e<=5,(0<b<=5 or 0<e<=5),min(di,dj)>5,min(du,dv)>8,h>0,m>0,d>70,unseen,x,y,(x+y)*unseen])
for (k,r),w in sorted(g.items()):print(k,'oth'if r else 'own',len(w),*[round(st.mean(v),4)for v in zip(*w)])
