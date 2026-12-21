from pathlib import Path
import sys,hashlib
d=Path(__file__).resolve().parent
b=Path("bin/v46_study")
out=Path("research/results/v46")
sys.path.insert(0,str(d.parent/'v44'))
import profile,pack,branch,deterministic
profile.b=pack.b=branch.b=deterministic.b=b
base=profile.base
counts=branch.counts
fixed=deterministic.fixed
def sub(s,x,y):
 assert s.count(x)==1,x
 return s.replace(x,y)
def write(name,t):
 (b/(name+'.cpp')).write_text(t)
def release(name,t,extra=()):
 pack.release(t,name,goal=65200,extra=extra)
sys.path.insert(0,str(d.parent/'v44'))
sys.path.insert(0,str(d))
