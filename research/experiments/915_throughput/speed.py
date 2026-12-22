# how fast can the corridor problem be solved? share of runs that return the known optimum, per time budget
import sys
from corridor import *
from corridor3 import setup,write
fam=sys.argv[1].split(',');W=int(sys.argv[2]);TLs=sys.argv[3].split(',');ns=int(sys.argv[4]);nw=int(sys.argv[5]);jobs=[];ref={}
for c in fam:
    f,b,t,N,r,rd,w=setup(c)
    for tag,(y,o) in (('best',r[-1]),('mid',r[len(r)//2])):
        q=SC+f'{b}_sp{tag}_{W}.in';write(t,N,rd(o),W,set(),q);ref[c,tag]=y;jobs+=[(c,tag,tl,f,q,s) for tl in TLs for s in range(ns)]
with ThreadPoolExecutor(nw) as ex: R=list(ex.map(lambda j:run(j[3],j[4],j[5]+300,j[2])[0],jobs))
d={}
for j,y in zip(jobs,R): d.setdefault(j[:3],[]).append(y)
for c in fam:
    for tag in ('best','mid'):
        print(c,tag,'W',W,'known %.3f |'%ref[c,tag],' '.join(f"{float(tl)/1.1:.2f}x: hit {sum(y>=ref[c,tag]-1e-4 for y in d[c,tag,tl])}/{ns} mean {sum(d[c,tag,tl])/ns-ref[c,tag]:+.3f}" for tl in TLs))
