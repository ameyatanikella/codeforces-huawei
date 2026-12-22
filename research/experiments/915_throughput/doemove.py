#!/usr/bin/env python3
"""doemove.py IN.jsonl[,..] CENTER.json|- OUT.json : shrink slopes/curvatures toward their overall spread, move each factor to its
predicted best level, write new {name:[low,high,centre,isint]} with the same relative half-width."""
import sys,json,math
from tunable import P
from doefit import read,fit
files,cen,out=sys.argv[1:4];lim=float(sys.argv[4]) if len(sys.argv)>4 else 1.0
o,sig,n=fit(read(files.split(',')))
lev={k:[v[1],v[2],v[0],v[3]] for k,v in P.items()}
if cen!='-':lev.update(json.load(open(cen)))
N=len(o);tb=max(0,sum(b*b-s*s for b,s,_,_ in o.values())/N);mc=sum(c for _,_,c,_ in o.values())/N;tc=max(1e-9,sum((c-mc)**2-cs*cs for _,_,c,cs in o.values())/N)
rows=[];new={}
for k,(b,s,c,cs) in o.items():
    # strong single effects keep their size; weak ones shrink to the overall spread
    keep=lambda x,e,t:max(t/(t+e*e),1-(1.5*e/x)**2 if x else 0)
    B=b*keep(b,s,tb);Cc=mc+(c-mc)*keep(c-mc,cs,tc);Cc=min(Cc,-.004)
    z=max(-lim,min(lim,-B/(2*Cc)));g=B*z+Cc*z*z;l,h,m,i=lev[k];rows.append((g,k,b/s,B,Cc,z))
    # geometric interpolation when all levels are positive
    if m>0 and l>0:
        f=(h/m)**z if z>0 else (m/l)**z;v=m*f;nl,nh=v*(l/m),v*(h/m)
    else:
        v=m+z*((h-m) if z>0 else (m-l));nl,nh=v-(m-l),v+(h-m)
    if i:
        if k.endswith('mask') or k in('amA','amB','gmask'):   # masks: 2^k-1
            q=round(math.log2(m+1)+(math.log2(h+1)-math.log2(m+1) if z>0 else math.log2(m+1)-math.log2(l+1))*z);v=2**q-1;nl,nh=2**(q-1)-1,2**(q+1)-1
        else:
            r=round(v);nl,nh=r-max(1,m-l),r+max(1,h-m);v=r
            if nl<0:nl=0
    new[k]=[nl,nh,v,i]
rows.sort(reverse=True);print('spread of true slopes %.4f, mean bend %.4f, predicted total gain %+.3f'%(tb**.5,mc,sum(r[0] for r in rows)))
for g,k,t,B,Cc,z in rows[:28]:print(f'{k:10s} t={t:+.1f} slope {B:+.4f} bend {Cc:+.4f} move {z:+.2f}: {lev[k][2]:g} -> {new[k][2]:.4g}  gain {g:.4f}')
json.dump(new,open(out,'w'))
