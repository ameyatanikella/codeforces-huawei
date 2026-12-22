"""plfit.py OUT [minrows] [casefilter]: effects of every setting on plain cases, in points per test"""
import json,sys,collections,math
def load(out,flt=None):
    F=json.load(open(out+'.fac'));names=list(F);R=[]
    for l in open(out+'.jsonl'):
        c,s,y,t,z=json.loads(l)
        if y>0 and (not flt or flt(c)):R.append((c,y,t,z))
    return F,names,R
def fit(out,flt=None):
    F,names,R=load(out,flt);by=collections.defaultdict(list)
    for r in R:by[r[0]].append(r)
    D=[]
    for c,v in by.items():
        P=[r[1] for r in v if r[2]=='P']
        if len(P)<4:continue
        m=sum(P)/len(P);k=(len(P)/(len(P)-1))**.5
        for r in v:D.append(((r[1]-m)*(k if r[2]=='P' else 1),r[2],r[3]))
    P=[(e,z) for e,t,z in D if t=='P'];mu=lambda v:sum(v)/len(v) if v else 0.
    s0=(sum(e*e for e,_ in P)/len(P))**.5;clip=3*s0;P=[(max(-clip,min(clip,e)),z) for e,z in P];s=(sum(e*e for e,_ in P)/len(P))**.5
    A={t:[max(-clip,min(clip,e)) for e,q,_ in D if q==t] for t in 'OC'}
    rows=[]
    for k,n in enumerate(names):
        g={x:[e for e,z in P if z[k]==x] for x in '-0+'};a,b,c=(mu(g[x]) for x in '-0+');na,nb,nc=(max(1,len(g[x])) for x in '-0+')
        slope=(c-a)/2;se=s*(1/na+1/nc)**.5/2;bend=(a+c)/2-b;bs=s*(1/na/4+1/nc/4+1/nb)**.5
        rows.append((n,slope,se,bend,bs))
    return F,names,rows,s,len(P),{t:(mu(v),s/max(1,len(v))**.5,len(v)) for t,v in A.items()}
if __name__=='__main__':
    F,names,rows,s,n,A=fit(sys.argv[1]);print(f'{n} perturbed runs, noise per run {s:.3f}; '+', '.join(f'{ {"O":"Crowd","C":"centre"}[t]} {m:+.4f}±{e:.4f} (n={k})' for t,(m,e,k) in A.items())+' vs perturbed average, points per test')
    tv=sum((r[1]/r[2])**2 for r in rows)/len(rows);print(f'mean t^2 {tv:.2f} (1.0 = pure noise)')
    for r in sorted(rows,key=lambda r:-abs(r[1]/r[2]))[:int(sys.argv[2]) if len(sys.argv)>2 else 24]:
        l,m,h,i=F[r[0]];print(f'{r[0]:9s} {l:g}|{m:g}|{h:g}'.ljust(36),f'slope {r[1]:+.4f} t {r[1]/r[2]:+5.1f}   bend {r[3]:+.4f} t {r[3]/r[4]:+.1f}')
