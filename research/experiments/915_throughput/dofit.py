"""dofit.py OUT [z|w] : one combined setting from a sweep. Case-noise weighted ridge fit (slopes + curvatures), checked on held-out runs."""
import json,statistics as st,collections,sys,math,random
from concurrent.futures import ProcessPoolExecutor
H='/Users/ameya/Downloads/files/research/experiments/915_throughput/'
def load(out,grp=''):
    cf=json.load(open(H+out+'.cfg'));Fx=cf['factors'];R=[json.loads(l) for l in open(H+out+'.jsonl')];R=[r for r in R if r[2]>0 and (not grp or (r[0][0]=='z')==(grp=='z'))]
    X=[(c,y,[0 if ch=='0' else (1 if ch=='+' else -1) for ch in z]) for c,s,y,t,z in R if t!='O'];g=collections.defaultdict(list)
    for c,y,x in X:g[c].append(y)
    sd={c:max(.012,st.stdev(v)) for c,v in g.items() if len(v)>5 and st.stdev(v)>.002};mu={c:st.mean(g[c]) for c in sd}
    return Fx,[(c,max(-3.5,min(3.5,(y-mu[c])/sd[c])),x) for c,y,x in X if c in sd],st.mean(sd.values())
def fit(a):
    D,tb,tq,passes=a;n=len(D[0][2]);N=len(D);s2=1.
    cm=collections.defaultdict(list)
    for i,(c,y,x) in enumerate(D):cm[c].append(i)
    e=[y for _,y,_ in D]
    for v in cm.values():
        m=sum(e[i] for i in v)/len(v)
        for i in v:e[i]-=m
    m2=.4;cols=[[(k,x[i]) for k,(_,_,x) in enumerate(D) if x[i]] for i in range(n)];mm=[len(c)/N for c in cols];b=[0.]*n;q=[0.]*n;q0=0.
    for it in range(passes):
        for i in range(n):
            C=cols[i];L=len(C)
            sp=sum(e[k] for k,x in C if x>0);sm=sum(e[k] for k,x in C if x<0)
            nb=((sp-sm)+b[i]*L)/(L+s2/tb);d=nb-b[i];b[i]=nb
            for k,x in C:e[k]-=d*x
        S=sum(e)
        for i in range(n):
            C=cols[i];L=len(C);m=mm[i];S=sum(e);sq=sum(e[k] for k,_ in C)-m*S;w=L*(1-m)
            nq=(sq+q[i]*w+q0*s2/tq)/(w+s2/tq);d=nq-q[i];q[i]=nq
            for k,_ in C:e[k]-=d
            dm=d*m
            e=[v+dm for v in e]
        q0=sum(q)/n
    return b,q,mm,q0,st.pstdev(e)
def cv(a):
    D,tb,tq,k=a;tr=[d for i,d in enumerate(D) if i%4!=k];te=[d for i,d in enumerate(D) if i%4==k];b,q,mm,q0,s=fit((tr,tb,tq,4))
    P=[sum(bi*xi for bi,xi in zip(b,x))+sum(qi*(xi*xi-m) for qi,xi,m in zip(q,x,mm)) for _,_,x in te];Y=[y for _,y,_ in te]
    mp,my=st.mean(P),st.mean(Y);c=sum((p-mp)*(y-my) for p,y in zip(P,Y));vp=sum((p-mp)**2 for p in P);vy=sum((y-my)**2 for y in Y)
    return c/(vp*vy)**.5,c/vp,len(te)
if __name__=='__main__':
    out=sys.argv[1];grp=sys.argv[2] if len(sys.argv)>2 else '';Fx,D,w=load(out,grp);random.Random(3).shuffle(D);F=list(Fx);n=len(F)
    G=[(tb,tq) for tb in (.0004,.0012,.003) for tq in (.0002,.001)]
    with ProcessPoolExecutor(4) as ex:
        r=list(ex.map(cv,[(D,tb,tq,k) for tb,tq in G for k in range(4)]))
        best=None
        for i,g in enumerate(G):
            v=r[4*i:4*i+4];c=st.mean(x[0] for x in v);sl=st.mean(x[1] for x in v);print('prior slope sd %.3f curv sd %.3f: held-out correlation %+.3f (se %.3f), calibration %.2f'%(g[0]**.5,g[1]**.5,c,1/len(D)**.5,sl))
            if best is None or c>best[0]:best=(c,g,sl)
    b,q,mm,q0,s=fit((D,*best[1],6));cal=max(0,min(1,best[2]));print('runs %d, average case noise %.4f, mean curvature %.4f, chosen prior %s'%(len(D),w,q0,best[1]))
    src=open(H+'tunable.py').read().split("if __name__")[0];ns={};exec(src,ns);PP={**ns['P'],**ns['EXTRA']};rows=[];T=[]
    for i in range(n):
        Q=min(q[i],q0*.5,-.003);x=max(-1.,min(1.,-b[i]/(2*Q)));l,m,h=Fx[F[i]];v=m
        if F[i] in('gmask','pmask','amA','amB','cwmask','pivmask','cmask','memoT'):v=(l if x<-.5 else h if x>.5 else m)
        elif x:
            e=l if x<0 else h;v=m*(e/m)**abs(x) if m>0 and e>0 else m+(e-m)*abs(x)
            if PP[F[i]][3]:v=int(round(v))
        if v!=m:rows.append((b[i]*x+Q*x*x,F[i],m,v,x));T.append('%s=%.5g'%(F[i],v))
    rows.sort(reverse=True);tot=sum(r[0] for r in rows);print('changed %d settings: predicted gain %.4f per wide case, after calibration %.4f'%(len(T),tot*w,tot*w*cal))
    print(' '.join('%s %.4g>%.4g'%(f,m,v) for _,f,m,v,x in rows[:30]));open(H+out+grp+'.tune','w').write(','.join(T))
