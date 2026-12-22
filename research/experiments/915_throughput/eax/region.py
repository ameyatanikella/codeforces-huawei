#!/usr/bin/env python3
"""region.py DIR PICK LEN,LEN MULT WORKERS [CASEGLOB]: re-solve a stretch of a finished route from scratch as an instance of its own (same objective up to a constant)
and compare with the stretch it replaces. MULT = time per agent relative to Crowd's full run."""
import sys,os,glob,re,subprocess as sp,statistics as st,collections
from concurrent.futures import ThreadPoolExecutor
d,pick,lens,mult,W=(sys.argv[1:6]+['']*5)[:5];g=sys.argv[6] if len(sys.argv)>6 else '*'
C='/Users/ameya/Downloads/files/bin/cf_local/cases/pA/';TL=1.26;SC='/private/tmp/claude-501/s/648241982013/scratchpad/reg/';os.makedirs(SC,exist_ok=True)
class Inst: pass
def load(f):
    t=open(f).read().split();it=iter(t);I=Inst();I.N=n=int(next(it));I.L0=int(next(it));I.B=int(next(it));I.a=[(float(next(it)),int(next(it)),int(next(it)),int(next(it))) for _ in range(n)]
    I.S=[[next(it) for _ in range(n)] for _ in range(n)];I.R=[[next(it) for _ in range(n)] for _ in range(n)]
    m=int(next(it));I.E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)];I.w=[(int(next(it))-1,int(next(it))-1) for _ in range(n)];return I
def parts(I,r):
    Q=sum(a[0] for a in I.a);G=E=0;T=I.L0;co=0
    for k,x in enumerate(r):
        q,o,p,po=I.a[x];co+=T*p+o*po;T+=o
        if k:G+=float(I.S[r[k-1]][x]);E+=float(I.R[r[k-1]][x])
    return Q,G,E,co
import math
def F(I,r):
    Q,G,E,co=parts(I,r);return math.log(Q+G)-co/I.B-.002*E if co<=I.B else -9
def valid(I,r):
    pos=[0]*I.N
    for k,x in enumerate(r):pos[x]=k
    return sorted(r)==list(range(I.N)) and all(pos[a]<pos[b] for a,b in I.E) and all(l<=pos[i]<=h for i,(l,h) in enumerate(I.w))
def sub(I,r,a,b,f): # agents r[a:b] are free, r[a-1] and r[b] stay as end points
    A=max(0,a-1);Z=min(I.N,b+1);ag=r[A:Z];n=len(ag);loc={x:i for i,x in enumerate(ag)};pos={x:k for k,x in enumerate(r)}
    Q,G,E,co=parts(I,r);T=I.L0+sum(I.a[x][1] for x in r[:A]);after=sum(I.a[x][2] for x in r[Z:])
    # cost outside: everything not caused by the agents in the piece
    t=I.L0;out=0
    for k,x in enumerate(r):
        q,o,p,po=I.a[x]
        if k<A or k>=Z:out+=t*p+o*po
        t+=o
    gin=sum(float(I.S[ag[i]][ag[i+1]]) for i in range(n-1))
    L=[f'{n} {T} {I.B}']
    for i,x in enumerate(ag):
        q,o,p,po=I.a[x];L.append(f'{q+(Q+G-gin-sum(I.a[y][0] for y in ag) if i==0 else 0):.3f} {o} {p} {po}')
    for M in (I.S,I.R):
        for x in ag:row=M[x];L.append(' '.join(row[y] for y in ag))
    ed=[(u,v) for u,v in I.E if u in loc and v in loc];L.append(str(len(ed)));L+= [f'{loc[u]+1} {loc[v]+1}' for u,v in ed]
    for i,x in enumerate(ag):
        l,h=I.w[x];l=max(l-A,0);h=min(h-A,n-1)
        if a>0 and i==0:l=h=0
        elif b<I.N and i==n-1:l=h=n-1
        else:l=max(l,1 if a>0 else 0);h=min(h,n-2 if b<I.N else n-1)
        L.append(f'{l+1} {h+1}')
    open(f,'w').write('\n'.join(L)+'\n');return A,Z,ag,out
if __name__=='__main__':
    cs=sorted(f[:-4] for f in glob.glob(f'{d}/{g}.all'));lens=[int(x) for x in lens.split(',')];J=[]
    for f in cs:
        c=os.path.basename(f);I=load(C+c+'.in');rs=[[int(x)-1 for x in l.split()] for l in open(f+'.all')];r=rs[int(pick)];f0=F(I,r);U=sum(a[0] for a in I.a)+100*(I.N-1)
        for n in lens:
            for a in range(0,I.N-n//2,n//2):J.append((c,I,r,f0,U,n,a,min(I.N,a+n)))
    def run(j):
        c,I,r,f0,U,n,a,b=j;f=f'{SC}{c}_{n}_{a}.in';A,Z,ag,out=sub(I,r,a,b,f)
        o=sp.run(['./g_crowd'],stdin=open(f),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=str(TL*float(mult)*(b-a)/I.N))).stdout.split();os.unlink(f)
        q=r[:A]+[ag[int(x)-1] for x in o]+r[Z:];ok=len(o)==len(ag) and valid(I,q);f1=F(I,q) if ok else -9
        return c,n,a,(math.exp(f1)-math.exp(f0))*100 if ok else 0,sum(x!=y for x,y in zip(q,r)) if ok else -1,(math.exp(f1)-math.exp(f0))/U*100*U if ok else -9
    with ThreadPoolExecutor(int(W)) as ex:R=list(ex.map(run,J))
    print('points here = 100*exp(F)/U')
    P={c:(I,sum(a[0] for a in I.a)+100*(I.N-1)) for c,I,*_ in J}
    D=collections.defaultdict(list)
    for c,n,a,x,m,_ in R:D[n].append((c,a,x/P[c][1]*1. if m>=0 else None,m))
    for n in lens:
        v=[x for x in D[n] if x[2] is not None];bad=len(D[n])-len(v);y=[x[2] for x in v]
        print(f'len {n}: {len(v)} stretches (failed {bad}) better {sum(z>1e-6 for z in y)/len(y):.0%} same {sum(abs(z)<=1e-6 for z in y)/len(y):.0%} median {st.median(y):+.4f} mean gain if kept when better {sum(max(0,z) for z in y)/len(y):+.4f}; per case, all stretches together {sum(max(0,z) for z in y)/2/len(cs):+.4f}')
        for c in cs:
            c=os.path.basename(c);w=[x for x in v if x[0]==c];print('   ',c,' '.join('%+.3f'%x[2] for x in w))
