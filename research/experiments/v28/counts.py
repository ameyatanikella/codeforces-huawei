import csv,math,statistics as st,random,itertools,sys,os,collections,hashlib,subprocess
from pathlib import Path
def read(tag,saved=False):
 rows=list(csv.DictReader(open(tag+'.csv')))
 assert len(rows)==225
 b=Path(os.environ['BINDIR'])
 d=Path(tag) if saved else b/tag
 for r in rows:
  order=d/r['order']
  assert hashlib.sha256(order.read_bytes()).hexdigest()==r['sha256']
  if saved:
   result=subprocess.check_output([b/'score',Path('../research_v20/bench_shadow_holdout')/r['file'],order],text=True)
   q=dict(l.split(': ',1)for l in result.splitlines()if ': 'in l)
   assert q['valid']=='yes' and all(q[k]==r[k] for k in ('points','gain','risk','cost'))
 print(tag,len(rows),'orders checked')
 return rows
def show(name,arr,ref):
 d=[x-y for x,y in zip(arr,ref)]
 rng=random.Random(4221)
 bs=sorted(sum(rng.choices(d,k=len(d))) for _ in range(10000))
 print(name,'total %.8f delta %.6f se %.6f WLT %d %d %d 95%% interval %.5f %.5f'%(sum(arr),sum(d),5*st.stdev(d),sum(x>1e-9 for x in d),sum(x< -1e-9 for x in d),sum(abs(x)<=1e-9 for x in d),bs[249],bs[9749]))
def scale(rows):
 d=collections.defaultdict(dict)
 for x in rows:d[float(x['tl']),x['file']][int(x['trial'])]=float(x['points'])
 files=sorted({x['file'] for x in rows});assert len(files)==25
 def avg(t,n):
  return [st.mean(max(q) for q in itertools.combinations(d[t,f].values(),n))for f in files]
 one=avg(4.75,1);long=avg(19,1);four=avg(4.75,4)
 show('one short',avg(1.1875,1),one)
 show('best four short',avg(1.1875,4),one)
 show('one normal',one,one)
 show('best four normal',four,one)
 show('one long',long,one)
 show('one long vs four normal',long,four)
 for t in [1.1875,4.75,19]:
  z=[x for x in rows if float(x['tl'])==t]
  print(t,'runs',len(z),'mean wall',round(st.mean(float(x['wall'])for x in z),4))
 gain=[u-v for u,v in zip(long,one)]
 print('Largest differences',sorted([(round(x,5),f)for x,f in zip(gain,files)],reverse=True)[:8])
def repeat(rows):
 d={(x['arm'],x['file'],int(x['seed'])):float(x['points']) for x in rows}
 assert len(d)==225
 files=sorted({x['file']for x in rows});seeds=sorted({int(x['seed'])for x in rows})
 def points(arm,seeds):
  return [st.mean(d[arm,f,i]for i in seeds)for f in files]
 for group in [[s]for s in seeds]+[seeds]:
  a,b,c=[points(k,group)for k in ('v27b','v28','v28b')]
  print('seeds',group,'v27b %.8f'%sum(a))
  show('v28',b,a);show('v28b',c,a);show('b vs a',c,b)
 for arm in ('v27b','v28','v28b'):
  t=[float(x['wall'])for x in rows if x['arm']==arm]
  print(arm,'mean/max wall',round(st.mean(t),5),max(t),'runs >=5',sum(x>=5 for x in t))
if __name__=='__main__':
 for name in sys.argv[1:]:
  if name in ('scale','repeat'):globals()[name](read(name,'saved'in sys.argv))
