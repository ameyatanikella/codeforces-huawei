"""Family-clustered comparisons on fixed-budget experiments, using only
interleaved controls measured in the same randomized batch."""
import csv,sys,json,statistics as st,hashlib,math
from pathlib import Path
from collections import defaultdict
from four import seeds
from compare_seeds import rows
p=Path(__file__).parent
root=Path('bin/stride')
def ensure(a,b):
 def get(k):
  rec=(root/k/'cmd.txt').read_text().splitlines()
  _,tag,folder,tl,*args=rec[0].split()
  extra=p/(tag+'.arms')
  if extra.exists():args.extend(extra.read_text().split())
  assert len(rec)==1+len(args)
  assert tl=='1.7' and all(x.endswith('-cpu')for x in args)
  for x in args:
   arm,file=x.split(':')
   assert (arm+' '+hashlib.sha256((root/file).read_bytes()).hexdigest())in rec
  return folder
 f=get(a)
 assert f==get(b)
 manifest=json.loads((root/f/'manifest.json').read_text())['cases']
 assert len(manifest)==50
 for v in manifest:
  assert hashlib.sha256((root/f/(v['id']+'.in')).read_bytes()).hexdigest()==v['sha']
 return {v['id']:v['profile']for v in manifest}
def compare(pairs,variant,ref):
 clusters=defaultdict(list)
 for a,b in pairs:
  assert a==b, "Use an interleaved control"
  ids=ensure(a,b)
  x,y=rows(a),rows(b)
  grab=lambda tbl,name,key:[tbl[name][key,t]for t in seeds]
  for f,no in ids.items():
   v=grab(x,variant,f)
   baseline=[grab(y,k,f)for k in ref]
   assert min(v)>0 and min(map(min,baseline))>0
   delta=[z-st.mean(w) for z,w in zip(v,zip(*baseline))]
   clusters[no].append([st.mean(delta),min(v)-st.mean(min(w)for w in baseline),*delta])
 assert len(clusters)==25 and all(len(pts)==2*len(pairs)for pts in clusters.values())
 means=[[st.mean(col)for col in zip(*g)]for g in clusters.values()]
 m=[sum(col)for col in zip(*means)]
 ds=[z[0]for z in means]
 se=5*st.stdev(ds)
 return [variant,'+'.join(a for a,b in pairs),'+'.join(ref),*map(lambda v:round(v,6),[*m,m[0]-2.064*se,m[0]+2.064*se,min(m[0]-v for v in ds),max(m[0]-v for v in ds)]),sum(z>1e-7 for z in ds),sum(z< -1e-7 for z in ds)]
if __name__=='__main__':
 name=sys.argv[1]
 with (p/(name+'.csv')).open('w',newline='')as f:
  w=csv.writer(f)
  w.writerow(['variant','expt','reference','delta25','delta_worst25',*seeds,'lo95','hi95','min_drop_one_family','max_drop_one_family','wins','losses'])
  for spec in sys.argv[2:]:
   var,base,tests=spec.split('/')
   val=compare([tuple(g.split(':'))for g in tests.split(',')],var,base.split('+'))
   print(*val);w.writerow(val)
