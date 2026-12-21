"""Score the geometric recall of products of single-trajectory prefix projections."""
import csv,os,subprocess,concurrent.futures,statistics
from pathlib import Path
from collections import defaultdict
D=Path(os.environ['D']);folder=Path('../v37')
groups=defaultdict(list)
for r in csv.DictReader(open('mentor1.csv')):
 if r['arm']=='ordinary':groups[r['file']].append(r)
def run(k):
 cand=[]
 for line in (D/'tutor'/(k+'.paths')).read_text().splitlines():
  cnt,n,*a=map(int,line.split());assert len(a)==n
  cand.append((cnt,min(a),min(a)+n,max(abs(j-v)for j,v in enumerate(a,min(a))),a))
 data=[]
 for r in groups[k]:
  expected=tuple(int(float(r[key]))for key in ('freq','left','right','span'))
  while cand:
   z=cand.pop(0)
   if z[:4]==expected:break
  else:raise ValueError((k,expected))
  data.append(' '.join(map(str,[z[1],z[2],r['gain'],*z[-1]])))
 res=subprocess.run([D/'project_support37',D/'ranks1'/(k+'_trellis:ROWS=1680.out'),D/'ledger'/(k+'_trellis:ROWS=1680:BEG=.28.bin')],input='\n'.join(data)+'\n',text=True,capture_output=True)
 assert not res.returncode,(k,res.stderr[-220:])
 out=[]
 for line in res.stdout.splitlines():
  ix,c,mode,slots,miss,longest,rare=map(int,line.split())
  r=groups[k][ix];n=int(float(r['right'])-float(r['left']))
  out.append(dict(file=k,ix=ix,gain=float(r['gain']),colors=c,mode=['stride','chunks','shuffle'][mode],n=n,slots=slots,missing=miss,longest=longest,rare=rare))
 return out
with concurrent.futures.ThreadPoolExecutor(max_workers=int(os.getenv('WORKERS','6'))) as pool:
 obs=sum(pool.map(run,sorted(groups)),[])
assert len(obs)==646*19
with (folder/'projection_reach.csv').open('w',newline='') as f:
 w=csv.DictWriter(f,list(obs[0]));w.writeheader();w.writerows(obs)
out=defaultdict(list)
for r in obs:out[r['colors'],r['mode']].append(r)
print('colors mode cover slot_recall count maxgap low_support')
for (c,m),rows in out.items():
 avg=lambda f:round(sum(r['gain']*f(r) for r in rows)/sum(r['gain']for r in rows),6)
 print(c,m,avg(lambda x:x['slots']==0),avg(lambda x:1-x['slots']/x['n']),sum(x['slots']==0 for x in rows),avg(lambda x:x['longest']),avg(lambda x:x['rare']/x['n']))
