"""Independently evaluate every test and full-time permutation using milli-units."""
from pathlib import Path
from decimal import Decimal as D
import csv,sys,json,hashlib,os,math,collections,statistics,subprocess as sp
b=Path(os.environ['BINDIR'])
orders=Path(os.getenv('ORDERS',str(b)))
seen=set()
def milli(x):
 s,_,t=x.partition(b'.')
 assert len(s)<=3 and (not t or len(t)<=3)
 return int(s)*1000+int(t.ljust(3,b'0'))
def digest(blob):return hashlib.sha256(blob).hexdigest()
def verify(p,rows):
 raw=p.read_bytes()
 assert digest(raw)==manifest[p.name]
 tok=raw.split()
 n,l,cap=map(int,tok[:3]);assert 1<=n<=500 and 0<l<=200000 and 0<cap<=10**15
 o=[];w=[];po=[];q=0
 for k in range(n):
  u=3+k*4;q+=milli(tok[u]);o.append(int(tok[u+1]));w.append(int(tok[u+2]));po.append(int(tok[u+3]))
 start=3+n*4;end=start+n*n*2
 ne=int(tok[end]);assert ne<=5000
 edges=[(int(tok[t])-1,int(tok[t+1])-1)for t in range(end+1,end+1+ne*2,2)]
 assert len(tok)==end+1+ne*2+n*2
 windows=[(int(tok[t]),int(tok[t+1]))for t in range(len(tok)-2*n,len(tok),2)]
 for tag,r in rows:
  fn=orders/tag/(p.stem+'_'+r['arm']+'.out');s=fn.read_bytes()
  assert digest(s)==r['sha256']and r['valid']=='1'and not int(r['exit'])and float(r['wall'])<5
  ids=s.split();assert len(ids)==n and all(x.isdigit()and len(x)<=10 for x in ids)
  order=[int(x)-1 for x in ids]
  assert sorted(order)==list(range(n))
  pos=[0]*n;G=E=C=0;prev=-1;T=l
  for k,i in enumerate(order,1):
   pos[i]=k;lo,hi=windows[i]
   assert lo<=k<=hi
   C+=T*w[i]+o[i]*po[i];T+=o[i]
   if prev>=0:
    t=start+prev*n+i;G+=milli(tok[t]);E+=milli(tok[t+n*n])
   prev=i
  assert C<=cap and all(pos[x]<pos[y]for x,y in edges)
  assert C==int(r['cost']) and cap==int(r['B'])and G==D(r['gain'])*1000 and E==D(r['risk'])*1000
  U=q+100000*(n-1)
  score=100*(D(q+G)/U if U else D(1))*(-D(C)/cap-D(E)/500000).exp()
  assert abs(score-D(r['points']))<D('5.1e-11'),(fn,score,r)
  if r['arm']=='v34'and tag in ['normal','trial']:
   check=sp.check_output([b/'score',p,fn],text=True)
   assert 'valid: yes'in check and r['points']in check
for split,tag in [('test','trial'),('full','normal')]:
 manifest={'%02d_%s.in'%(x['profile'],x['group']):x['sha256']for x in json.load(open(split+'_manifest.json'))}
 assert not set(manifest.values())&seen
 seen.update(manifest.values())
 group=collections.defaultdict(list);raw=[]
 for a in [tag,tag+'_retry']:
  if not Path(a+'.csv').exists()or not (orders/a).is_dir():continue
  for x in csv.DictReader(open(a+'.csv')):
   raw.append(x);group[x['file']].append((a,x))
 assert set(manifest)==set(group)
 for p,rows in group.items():verify(b/split/p,rows)
 print(tag,'independent checks',len(raw),'inputs',len(group))
 jobs=list(csv.DictReader(open(tag+'_fair.csv')))
 assert all(x in raw for x in jobs)
 assert len({(r['file'],r['arm'])for r in jobs})==len(jobs)==len(group)*(6 if tag=='trial'else 4)
 for a in sorted(set(z['arm']for z in jobs)):
  q=[z for z in jobs if z['arm']==a]
  print(a,'n',len(q),'sum',sum(D(v['points'])for v in q),'wall cpu mb maxima',*[max(float(z[k])for z in q)for k in ['wall','cpu','mb']])
