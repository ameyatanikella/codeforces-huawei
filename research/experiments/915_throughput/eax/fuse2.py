#!/usr/bin/env python3
"""fuse2.py DIR GROUPSIZE TL WORKERS GLOB : contract the links shared by a group of routes to single nodes, solve that smaller instance, expand.
TL is the time of the small solve in Crowd clock units (a full run is 1.26)"""
import sys,os,glob,re,math,subprocess as sp,statistics as st,bisect
from concurrent.futures import ThreadPoolExecutor
from region import load,parts,F,valid
C='/Users/ameya/Downloads/files/bin/cf_local/cases/pA/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/reg/'
def contract(I,rs,f):
    N=I.N;nx=[{r[k]:r[k+1] for k in range(N-1)} for r in rs];A=max(rs,key=lambda r:F(I,r));pieces=[];cur=[A[0]]
    for k in range(1,N):
        if all(n.get(A[k-1])==A[k] for n in nx):cur.append(A[k])
        else:pieces.append(cur);cur=[A[k]]
    pieces.append(cur);K=len(pieces);own={x:i for i,p in enumerate(pieces) for x in p}
    Q,G,E,co=parts(I,A);start=[];s=0
    for p in pieces:start.append(s);s+=len(p)
    O=[sum(I.a[x][1] for x in p) for p in pieces];P=[sum(I.a[x][2] for x in p) for p in pieces]
    t=I.L0;c2=0
    for p in range(K):c2+=t*P[p];t+=O[p]
    const=co-c2;gin=sum(float(I.S[p[i]][p[i+1]]) for p in pieces for i in range(len(p)-1));z=min((i for i in range(K) if O[i]>0),key=lambda i:O[i])
    L=[f'{K} {I.L0} {I.B}']
    for i in range(K):L.append(f'{(Q+gin if i==0 else 0):.3f} {O[i]} {P[i]} {round(const/O[z]) if i==z else 0}')
    for M in (I.S,I.R):
        for p in pieces:row=M[p[-1]];L.append(' '.join(row[q[0]] if q is not p else '0' for q in pieces))
    ed=sorted({(own[u],own[v]) for u,v in I.E if own[u]!=own[v]});L.append(str(len(ed)));L+=[f'{u+1} {v+1}' for u,v in ed]
    for i,p in enumerate(pieces):
        l=max(I.w[x][0]-j for j,x in enumerate(p));h=min(I.w[x][1]-j for j,x in enumerate(p))
        a=bisect.bisect_left(start,l);b=bisect.bisect_right(start,h)-1;a=min(a,i);b=max(b,i);L.append(f'{a+1} {b+1}')
    open(f,'w').write('\n'.join(L)+'\n');return pieces
def merge(I,rs,tl,seed,tag,binary='./g_crowd'):
    f=f'{SC}{tag}.in';ps=contract(I,rs,f);p=sp.run([binary],stdin=open(f),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=str(tl),ROUTE_RNG=str(seed)));o=p.stdout.split();os.unlink(f)
    if len(o)!=len(ps):return None,len(ps),'none'
    q=[x for y in o for x in ps[int(y)-1]];return q,len(ps),'ok' if valid(I,q) else 'windows'
if __name__=='__main__':
    d,m,tl,W,g=sys.argv[1:6];m=int(m);cs=sorted(os.path.basename(f)[:-4] for x in g.split(',') for f in glob.glob(f'{d}/{x}.all'));D={}
    for c in cs:
        I=load(C+c+'.in');D[c]=(I,[[int(x)-1 for x in open(f'{d}/{c}.{s}').read().split()] for s in range(1,9)],sum(a[0] for a in I.a)+100*(I.N-1))
    def run(j):
        c,k=j;I,rs,U=D[c];pt=lambda r:100*math.exp(F(I,r))/U;par=rs[k*m:k*m+m];q,K,w=merge(I,par,float(tl),k+5,f'f2_{d}_{c}_{m}_{k}_{tl}')
        return c,k,max(pt(r) for r in par),pt(q) if q else -1,K,w
    with ThreadPoolExecutor(int(W)) as ex:R=list(ex.map(run,[(c,k) for c in cs for k in range(8//m)]))
    A=[];B=[];Z=[]
    for c in cs:
        I,rs,U=D[c];M=st.mean(100*math.exp(F(I,r))/U for r in rs);T=max(100*math.exp(F(I,r))/U for r in rs);q=[r for r in R if r[0]==c]
        for r in q:B.append(r[2]-M);A.append((r[3] if r[5]=='ok' else r[2])-M);Z.append(max(r[2],r[3] if r[5]=='ok' else 0)-M)
        print(c,'pieces',' '.join(str(r[4]) for r in q),'| best parent',' '.join('%+.3f'%(r[2]-M) for r in q),'| merged',' '.join('%+.3f%s'%(r[3]-M,'' if r[5]=='ok' else '('+r[5]+')') for r in q),'| best of 8 %+.3f'%(T-M))
    print(f'groups of {m}, merge time {tl}: x25 vs one run: best parent {25*st.mean(B):+.2f}, merged (legal) {25*st.mean(A):+.2f}, better of both {25*st.mean(Z):+.2f}')
