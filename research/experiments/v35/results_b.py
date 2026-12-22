"""Independent verification from input tokens and order bytes using suffix prices."""
import csv, hashlib, os, math, sys
from decimal import Decimal as D
from collections import defaultdict
from pathlib import Path
base=Path(os.environ['D'])
def rescore(p,order):
 it=iter(p.read_bytes().split());n,L,B=[int(next(it)) for _ in range(3)]
 assert sorted(order)==list(range(n))
 pos=[0]*n
 for k,v in enumerate(order):pos[v]=k
 q,o,pin,pout=[],[],[],[]
 for i in range(n):
  q.append(float(next(it)));o.append(int(next(it)));pin.append(int(next(it)));pout.append(int(next(it)))
 def get_sum():
  ans=0.
  for v in range(n):
   row=[next(it)for _ in range(n)]
   if pos[v]+1<n:ans+=float(row[order[pos[v]+1]])
  return ans
 G=get_sum();E=get_sum()
 for _ in range(int(next(it))):assert pos[int(next(it))-1]<pos[int(next(it))-1]
 for v in range(n):
  assert int(next(it))<=pos[v]+1<=int(next(it))
 assert next(it,None)==None
 suffix=sum(pin);C=L*suffix+sum(x*y for x,y in zip(o,pout))
 for v in order:
  suffix-=pin[v]
  C+=o[v]*suffix
 assert C<=B
 upper=sum(q)+100*(n-1)
 return C,B,G,E,100*((sum(q)+G)/upper if upper else 1)*math.exp(-C/B-.002*E)
def inputs(name,f):
 if f.startswith('shh_'):return Path('../research_v20/bench_shadow_holdout',f+'.in')
 if name in ["stress_b","controlled_b"]:return next(base.glob(('world3501' if name=="stress_b" else 'axes3501')+'/*/'+f+'.in'))
 return base/f.split('_')[0]/(f+'.in')
def audit(name):
 group=defaultdict(dict)
 rows=list(csv.DictReader(open(name+'.csv')))
 for r in rows:
  a,f=r['arm'],r['file'];assert (r['valid']=='1' or (float(r['time'])>=5 and float(r['points'])==0)) and r['exit']=='0' and a not in group[f],(f,a,r)
  out=base/name/(f+'_'+a+'.out')
  assert hashlib.sha256(out.read_bytes()).hexdigest()==r['sha256']
  assert not out.with_suffix('.err').read_bytes()
  c,b,g,e,p=rescore(inputs(name,f),[int(x)-1 for x in out.read_bytes().split()])
  assert (c,b)==(int(r['cost']),int(r['B'])) and abs(g-float(r['G']))<1e-6 and abs(e-float(r['E']))<1e-6 and (r['valid']=='0' or abs(p-float(r['points']))<1.e-9)
  group[f][a]=r
 print(name,len(rows),'verified')
 for a in ['v20','v27b','v35b']:
  z=[x[a]for x in group.values()]
  print(a,'points',sum(D(r['points'])for r in z),'max wall, cpu, rss',*(max(float(r[k])for r in z)for k in ['time','cpu','rss']))
 for a in ['v20','v27b']:
  dx={k:D(v['v35b']['points'])-D(v[a]['points'])for k,v in group.items()}
  large=[d for k,d in dx.items()if '_N' in k and int(k.split('_N')[1])>=490]
  print('v35b vs',a, 'total',sum(dx.values()),'N>=490',len(large),sum(large),'WLT',*[sum((v>0)-(v<0)==s for v in dx.values())for s in (1,-1,0)])
 if name=="margin":
  with open('../../results/scorecards/v35b_default_time.csv','w')as file:
   w=csv.writer(file);arms=['v20','v27b','v35b']
   w.writerow(['local_instance']+[a+'_'+k for a in arms for k in ['points','wall_s','cpu_s','peak_mib']]+['v35b_minus_v20','v35b_minus_v27b','v35b_cost','budget','v35b_valid','v35b_under_5s'])
   for k,q in sorted(group.items()):
    x=q['v35b']
    w.writerow([k]+[q[a][v]for a in arms for v in ['points','time','cpu','rss']]+[D(x['points'])-D(q[a]['points'])for a in arms[:2]]+[x[v]for v in ['cost','B','valid']]+[int(float(x['time'])<5)])
if __name__=='__main__':
 for name in sys.argv[1:]:audit(name)
