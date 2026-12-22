"""One fresh trajectory per case. Targets are independent full-length
routes already scored on that same generated instance. No nearby seed
stands in for a matched input. Keep fold definitions separate by family."""
import csv,sys,os,subprocess as sp,concurrent.futures as cf,struct,math
from pathlib import Path
from collections import defaultdict
d=Path(__file__).parent;b=Path('bin/sparrow')
def collect(opts):
 name,parts=opts
 t=b/('aperture_'+name);t.mkdir(exist_ok=True)
 tasks=[]
 for tag,folder,seed in parts:
  data=defaultdict(dict)
  for r in csv.DictReader((d/(tag+'.csv')).open()):
   assert float(r['points'])>0
   n=r['name']
   if n.startswith('v38_')or n=='v36d':continue
   data[r['case']][n]=float(r['points'])
  assert len(data)==25
  for c,g in data.items():
   assert len(g)>=12
   n=int(c.split('_N')[1])
   p=b/folder/(c+'.in');assert p.exists() and n>=50
   names=sorted(g,key=g.get,reverse=True)
   target=t/(tag+'_'+c+'.target');u=t/(tag+'_'+c+'.dat')
   a=[]
   for k in names:
    f=b/tag/(c+'_'+k+'.out')
    txt=f.read_text().strip().replace('\n',' ')
    assert sorted(map(int,txt.split()))==list(range(1,n+1))
    a.append(txt)
   result=f'{n} {len(names)}\n'+'\n'.join(a)+'\n'
   if target.exists():assert target.read_text()==result
   else:target.open('x').write(result)
   tasks.append((p,target,u,seed,n))
 def run(args):
  p,target,u,seed,n=args
  if not u.exists():
   tmp=u.with_suffix('.capture')
   assert not tmp.exists()
   env=dict(os.environ,AP_OUTPUT=str(tmp),ROUTE_TL='1.86',ROUTE_RNG=str(seed))
   out=u.with_suffix('.out')
   with p.open()as inp,out.open('w')as ans:
    sp.run([b/'aperture'],stdin=inp,stdout=ans,check=True,env=env,timeout=8)
   sp.run(['bin/scorer',p,out],stdout=sp.DEVNULL,check=True)
   tmp.rename(u)
  snaps=0
  with u.open('rb')as f:
   while buf:=f.read(12):
    count,fraction=struct.unpack('=id',buf)
    assert 0<fraction<=1 and count==n-1
    raw=f.read(count*104);assert len(raw)==count*104
    pair=list(struct.iter_unpack('=ii96x',raw))
    assert all(0<=a<n and 0<=h<n and a!=h for a,h in pair)
    assert len({a for a,h in pair})==len({h for a,h in pair})==count
    nxt=dict(pair);seen=set();k=next(iter(set(range(n))-{v for a,v in pair}))
    while k!=-1:
     assert k not in seen
     seen.add(k);k=nxt.get(k,-1)
    assert len(seen)==n
    snaps+=1
  assert 8<=snaps<=12,(p,snaps)
  return snaps
 with cf.ThreadPoolExecutor(6)as pool:snaps=list(pool.map(run,tasks))
 lines=''.join(f'{target} {u}\n' for p,target,u,seed,n in tasks)
 with (d/('aperture_'+name+'.lst')).open('x')as f:f.write(lines)
 print(name,'trajectories',len(tasks),'snapshots',sum(snaps),flush=True)
if __name__=='__main__':
 for key,parts in [('north',[('firelight0','ascent',6347285),('firelight1','arroyo',2951886)]),('south',[('firelight2','crater',8163217),('firelight3','clearing',1584993)])]:
  if key in sys.argv:collect((key,parts))
