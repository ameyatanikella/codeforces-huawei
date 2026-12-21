"""Four jobs where an optimum is a path through distinct generated prefix sets."""
import os,itertools,subprocess,math
from pathlib import Path
folder=Path('projection4')
folder.mkdir(exist_ok=True)
inst=folder/'example.in'
opt=(3,1,2,4)
base=(1,2,3,4)
edges=set(zip(opt,opt[1:]))
s='4 1 20\n'+'10 1 1 1\n'*4
s+=''.join(' '.join(str(100*int((i,j)in edges))for j in base)+'\n'for i in base)
s+='0 0 0 0\n'*4+'0\n'+'1 4\n'*4
inst.write_text(s)
def scalar(t):
    return (40+sum(100 for z in zip(t,t[1:])if z in edges))*100/340*math.exp(-14/20)
def check(label,t):
    out=folder/(label+'.out')
    out.write_text(' '.join(map(str,t))+'\n')
    z=subprocess.check_output([Path(os.environ['D'])/'score',inst,out],text=True)
    (folder/(label+'.score')).write_text(z)
    p=float(z.split()[-1])
    assert abs(p-scalar(t))<1.e-9
    print(label,*t,p)
rows=[(1,4,2,3),(2,1,4,3),(3,1,4,2),(2,3,1,4)]
families={frozenset(t[:i])for i in range(5)for t in rows}
cover=[t for t in itertools.permutations(base)if all(frozenset(t[:i])in families for i in range(5))]
assert len(cover)==12 and all(t.index(1)<t.index(4)for t in cover)
assert max(cover,key=scalar)==opt and max(map(scalar,rows))<scalar(opt)
for i,t in enumerate([base,*rows,opt]):check(('base','row0','row1','row2','row3','best')[i],t)
