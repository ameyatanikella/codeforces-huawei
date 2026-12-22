#!/usr/bin/env python3
"""region2.py OUT "DIR:PICK|G0" STEPS "LEN:MULT,.." WORKERS CASEGLOB : repeated re-solving of random stretches, keeping improvements. Prints gain per case against extra time (in full runs)."""
import sys,os,glob,re,random,math,subprocess as sp,statistics as st,collections,json
from concurrent.futures import ThreadPoolExecutor
from region import load,parts,F,valid,sub,C
SC='/private/tmp/claude-501/s/648241982013/scratchpad/reg/'
TL=1.26
def step(c,I,r,a,b,mult,seed,tag):
    f=f'{SC}{tag}_{c}_{seed}_{a}_{b}_{mult}.in';A,Z,ag,out=sub(I,r,a,b,f)
    p=sp.run(['./g_crowd'],stdin=open(f),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=str(TL*mult*(b-a)/I.N),ROUTE_RNG=str(seed)));o=p.stdout.split()
    if len(o)!=len(ag):os.rename(f,SC+'failed_'+os.path.basename(f));return None,'none'
    os.unlink(f);q=r[:A]+[ag[int(x)-1] for x in o]+r[Z:]
    if not valid(I,q):return None,'invalid'
    return q,'ok'
def chain(j):
    c,src,pick,n,mult,steps,seed=j;I=load(C+c+'.in');rs=[[int(x)-1 for x in l.split()] for l in open(f'{src}/{c}.all')];r=rs[pick];U=sum(a[0] for a in I.a)+100*(I.N-1);pt=lambda q:math.exp(F(I,q))*100/U
    rnd=random.Random(seed*1000+n);p0=p=pt(r);log=[];last=None;kinds=collections.Counter()
    for s in range(steps):
        m=min(n,I.N);a=rnd.randrange(-m//4,I.N-m+m//4+1);a=max(0,min(I.N-m,a));q,w=step(c,I,r,a,a+m,mult,seed*100+s,'c')
        if q is None:kinds[w]+=1
        else:
            y=pt(q);kinds['better' if y>p+1e-9 else 'same' if y>p-1e-9 else 'worse']+=1
            if y>p:p=y;r=q
        log.append(p-p0)
    return c,n,mult,seed,p0,log,kinds
if __name__=='__main__':
    out,src,steps,arms,W,g=sys.argv[1:7];d,picks=src.split(':');cs=sorted(os.path.basename(f)[:-4] for x in g.split(',') for f in glob.glob(f'{d}/{x}.all'));arms=[(int(a.split(':')[0]),float(a.split(':')[1])) for a in arms.split(',')]
    J=[(c,d,int(p),n,m,int(steps),11+int(p)) for n,m in arms for c in cs for p in picks.split('+')]
    with ThreadPoolExecutor(int(W)) as ex:R=list(ex.map(chain,J))
    json.dump([(c,n,m,s,p0,l,dict(k)) for c,n,m,s,p0,l,k in R],open(out+'.json','w'))
    for n,m in arms:
        q=[x for x in R if x[1]==n and x[2]==m];K=sum((x[6] for x in q),collections.Counter());S=int(steps);t=st.mean(m*min(n,int(x[0].split('N')[-1]))/int(x[0].split('N')[-1]) for x in q)
        print(f'len {n} time x{m} ({t:.2f} runs per step) {dict(K)} | mean gain x25 after '+' '.join(f'{k}: {25*st.mean(x[5][k-1] for x in q):+.2f}@{k*t:.1f}' for k in (1,2,3,4,6,8,12,16,24) if k<=S))
