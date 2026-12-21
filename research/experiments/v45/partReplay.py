"""Count improvements over completed and pre-finish v38 answers at equal inputs."""
from common import *
import subprocess,csv,statistics as st,os
root=Path('bin/v44_study')
with (out/'partReplay.csv').open('w') as f:
 w=csv.writer(f)
 w.writerow('stage width name n moves multi before after elapsed'.split())
 for stage in (2,0):
  for width in (6,32):
   scores=[];complex=0;dt=[]
   for p in sorted((root/'walk').glob('*.seq')):
    name=p.name.split('.')[0];inp=root/'dev'/(name+'.in')
    env=os.environ|dict(STAGE=str(stage),WIDTH=str(width),SEQ=str(p),REPS='3')
    t=subprocess.run([b/'part'],input=inp.read_bytes(),capture_output=True,env=env,check=True)
    (b/'part.out').write_bytes(t.stdout)
    score=subprocess.check_output([b/'scorer',inp,b/'part.out']).split()[-1]
    m,n=[u.split()for u in t.stderr.decode().splitlines() if u.startswith(('moves','base'))]
    a,v,s=map(float,n[-3:])
    assert abs(float(score)-v)<1e-8 and v+1e-10>=a
    w.writerow([stage,width,name,len(t.stdout.split()),*m[1:],a,v,s])
    scores.append(v-a);dt.append(s);complex+=int(m[2])
   print(stage,width,len(scores),'improved',sum(x>1e-9 for x in scores),'multi',complex,'delta/25',round(st.mean(scores)*25,6),'time ms',round(st.mean(dt)*1000,2),flush=True)
