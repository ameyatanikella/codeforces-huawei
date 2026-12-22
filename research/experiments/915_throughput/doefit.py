#!/usr/bin/env python3
"""doefit.py FILE.jsonl.. : effect of each setting on the 25-test total (going centre->high), with SE, plus curvature."""
import sys,json,math,collections
from tunable import P
names=list(P);ALL=['p%02d'%i for i in range(1,26)]
def read(files):
    R=[]
    for f in files:
        for l in open(f):
            c,s,y,z=json.loads(l)
            if y>0:R.append((c,c.split('/')[1][:3],y,[('-0+').index(x)-1 for x in z]))
    return R
def fit(R,wins=2.6):
    by=collections.defaultdict(list)
    for r in R:by[r[0]].append(r)
    fam=collections.defaultdict(list)
    for c,v in by.items():
        if len(v)<3:continue
        m=sum(r[2] for r in v)/len(v);g=(len(v)/(len(v)-1))**.5
        for r in v:fam[r[1]].append(((r[2]-m)*g,r[3]))
    sig={f:(sum(e*e for e,_ in v)/len(v))**.5 for f,v in fam.items()}
    fam={f:[(max(-wins*sig[f],min(wins*sig[f],e)),z) for e,z in v] for f,v in fam.items()}
    out={}
    for k,n in enumerate(names):
        b=v2=cu=cv=0
        for f,v in fam.items():
            zz=sum(z[k]**2 for _,z in v);s=(sum(e*e for e,_ in v)/len(v))**.5
            if zz<4:continue
            b+=sum(e*z[k] for e,z in v)/zz;v2+=s*s/zz
            a=[e for e,z in v if z[k]];o=[e for e,z in v if not z[k]]
            if len(a)>2 and len(o)>2:cu+=sum(a)/len(a)-sum(o)/len(o);cv+=s*s*(1/len(a)+1/len(o))
        out[n]=(b,v2**.5,cu,cv**.5)
    return out,sig,{f:len(v) for f,v in fam.items()}
if __name__=='__main__':
    R=read(sys.argv[1:]);o,sig,n=fit(R)
    print('runs',len(R),'noise per family sum %.3f'%sum(sig.values()))
    t={k:v[0]/v[1] for k,v in o.items()};chi=sum(x*x for x in t.values())/len(t)
    print('mean t^2 %.2f (1.0 = pure noise); mean curvature %.4f'%(chi,sum(v[2] for v in o.values())/len(o)))
    for k in sorted(o,key=lambda k:-abs(t[k]))[:30]:
        b,s,c,cs=o[k];print(f'{k:10s} {"up" if b>0 else "down":4s} {abs(b):.4f} ±{s:.4f} t={t[k]:+.1f}  bend {c:+.4f}±{cs:.4f}')
