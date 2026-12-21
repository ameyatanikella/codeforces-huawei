from common import *
import subprocess,collections,csv,statistics as st,os
root=Path('bin/v44_study')
width=int(os.getenv('WIDTH','128'))
limit=int(os.getenv('LENGTH','5'))
assert 1<=limit<=5
with (out/('bridges'+str(width)+'.csv')).open('w')as f:
 w=csv.writer(f)
 w.writerow('stage size name eligible paths used tangent delta time'.split())
 for stage in (2,0):
  rows=collections.defaultdict(list)
  for p in sorted((root/'walk').glob('*.seq')):
   name=p.name.split('.')[0];inp=root/'dev'/(name+'.in')
   t=subprocess.run([b/'bridges'],input=inp.read_bytes(),capture_output=True,env=os.environ|dict(STAGE=str(stage),SEQ=str(p),WIDTH=str(width),LENGTH=str(limit)),check=True)
   (b/'bridge.out').write_bytes(t.stdout)
   val=float(subprocess.check_output([b/'scorer',inp,b/'bridge.out']).split()[-1])
   lines=t.stderr.decode().splitlines()
   assert abs(val-float(lines[-1].split()[-2]))<1e-8
   prior=-1
   for l in lines[:-1]:
    _,k,n,v,u,gain,points,time=l.split()
    assert float(gain)+1.e-9>=prior
    prior=float(gain)
    w.writerow([stage,k,name,n,v,u,gain,points,time])
    rows[k].append([int(v),int(u),float(points),float(time),float(lines[-1].split()[2])-float(lines[-1].split()[4])])
  for k,r in rows.items():
   visits,used,points,sec,reference=zip(*r)
   print(stage,k,len(r),sum(visits),'completions, long jumps',sum(used),'improved',sum(x>1e-9 for x in points),'delta/25',round(st.mean(points)*25,6),'average ms',round(st.mean(sec)*1000,2),'v38 full trellis',round(st.mean(reference)*25,6)if stage==0 else 'n/a',flush=True)
