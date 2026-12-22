# layout from the simple engine, then the exact finish by Crowd inside +-W positions
import sys
from corridor import *
from corridor3 import setup,write
fam=sys.argv[1].split(',');W=int(sys.argv[2]);ns=int(sys.argv[3]);nw=int(sys.argv[4]);arms=sys.argv[5:]  # "name:TL:ENV=..;ENV=.."
info={c:setup(c) for c in fam}
def one(j):
    c,a,s=j;f,b,t,N,r,rd,w=info[c];n,tl,ev=(a+'::').split(':')[:3]
    e=dict(kv.split('=') for kv in ev.split(';') if kv)
    y,o=run(f,f,s+40,tl,'./swift3',e)
    if y<0: return y,y
    q=SC+f'{b}_hy{n}{s}.in';write(t,N,rd(o),W,set(),q);z,_=run(f,q,s+50,'.33');return y,z
jobs=[(c,a,s) for c in fam for a in arms for s in range(ns)]
with ThreadPoolExecutor(nw) as ex:R=list(ex.map(one,jobs))
m=lambda v:sum(v)/len(v)
for c in fam:
    r=info[c][4];ones=[y for y,o in r if '_c1' in o or '_c2' in o or 'x1' in o]
    print(c,'crowd 1x mean %.3f (n%d)'%(m(ones),len(ones)),'|',' | '.join(f"{a.split(':')[0]}: raw {m([x[0] for x,j in zip(R,jobs) if j[:2]==(c,a)]):.3f} finished {m([x[1] for x,j in zip(R,jobs) if j[:2]==(c,a)]):.3f}" for a in arms))
