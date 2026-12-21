# usage: python3 gen_sets.py DIR OFFSET  -> DIR/{hard,fp,mixed,varied}
import sys,subprocess
from pathlib import Path
sys.path.insert(0,'calib')
import gen_param as g
root=Path(sys.argv[1]);off=int(sys.argv[2])
for fam,manifest in [('hard','hardset'),('fp','fpset')]:
 path=root/fam;path.mkdir(parents=True,exist_ok=True)
 for line in open('research_v5/hard/'+manifest+'.manifest'):
  if not line.strip() or line.startswith('#'):continue
  name,n,s,*k=line.split()
  with open(path/(name+'.in'),'w') as f:f.write(g.make(int(n),str(int(s)+off),g.parse(k)))
subprocess.run(['python3','gen.py',str(root/'mixed'),'--seed',str(off%1000003)],check=True,stdout=subprocess.DEVNULL)
path=root/'varied';path.mkdir(exist_ok=True)
for j in range(24):
 n=[80,160,240,300,400,500][j%6]
 p=g.parse([]);p.update(edges=[0.2,1,2,4][j//6],win=[.15,.4,.9,1][(j+j//6)%4],gexp=[1,4,1.5][j%3],span=[0,40][(j+j//6)%2],L0=[1000,200000][j%2],pinlog=(j//2)%2,pin=5000,omax=50000,slack=1.2+.2*(j%4),plant=[0,.65,.3,0][j%4],rcorr=[.25,0,0,.75][(j+j//6)%4],clus=[.4,0,.7][(j+j//6)%3])
 with open(path/('v%02d_%03d.in'%(j,n)),'w') as f:f.write(g.make(n,str(off+7+j),p))
