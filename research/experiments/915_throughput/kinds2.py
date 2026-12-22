import sys,os,glob,subprocess as sp,statistics as st,math,json
C='/Users/ameya/Downloads/files/bin/cf_local/cases/pA/';S='/private/tmp/claude-501/s/648241982013/scratchpad/k2_'
F=json.load(open('eax/feats.json'))
def load(f):
    t=open(f).read().split();n=int(t[0]);L0=int(t[1]);B=int(t[2]);p=3;Q=[];O=[];I=[];U=[]
    for i in range(n):Q.append(float(t[p]));O.append(int(t[p+1]));I.append(int(t[p+2]));U.append(int(t[p+3]));p+=4
    G=[list(map(float,t[p+i*n:p+i*n+n])) for i in range(n)];p+=n*n
    R=[list(map(float,t[p+i*n:p+i*n+n])) for i in range(n)];p+=n*n
    M=int(t[p]);p+=1;E=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(M)];p+=2*M
    W=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(n)]
    return n,L0,B,Q,O,I,U,G,R,E,W
print('slot N M K/N cost/B Qsum G  mean link  top5 link mean  q99   risk  dCost(sorted by ratio) corr(pos,ratio)')
for slot in map(int,sys.argv[1].split(',')):
    f=sorted(glob.glob(C+'A%02d_0_*.in'%slot))[0];b=os.path.basename(f)
    o=S+b+'.out'
    if not os.path.exists(o):open(o,'wb').write(sp.run(['./g_wst'],stdin=open(f),capture_output=True,env=dict(os.environ,ROUTE_TL='2.26')).stdout)
    n,L0,B,Q,O,I,U,G,R,E,W=load(f);p=[int(x)-1 for x in open(o).read().split()][-n:]
    c=L0;cost=0;T=[]
    for a in p:cost+=I[a]*c+U[a]*O[a];c+=O[a];T.append(c)
    base=sum(I[a]*L0+U[a]*O[a] for a in range(n))
    g=[G[a][b2] for a,b2 in zip(p,p[1:])];r=[R[a][b2] for a,b2 in zip(p,p[1:])]
    tops=[st.mean(sorted(G[a])[-5:]) for a in range(n)];fl=sorted(x for row in G for x in row)
    q=sorted(range(n),key=lambda a:O[a]/max(1,I[a]));cc=L0;cmin=0
    for a in q:cmin+=I[a]*cc+U[a]*O[a];cc+=O[a]
    ra=[math.log((O[a]+1)/(I[a]+1)) for a in p];mx=st.mean(range(n));mr=st.mean(ra);cor=sum((i-mx)*(x-mr) for i,x in enumerate(ra))/math.sqrt(sum((i-mx)**2 for i in range(n))*sum((x-mr)**2 for x in ra))
    print(f"{slot:2d} {n} {len(E):4d} {F[b]['KN']:.2f} | cost/B {cost/B:.3f} fixed {base/B:.3f} ratio-order {cmin/B:.3f} | Q {sum(Q):.0f} G {sum(g):.0f} link {st.mean(g):.1f} top5 {st.mean(tops):.1f} all-pairs median {fl[len(fl)//2]:.1f} q90 {fl[int(.9*len(fl))]:.1f} q99 {fl[int(.99*len(fl))]:.1f} max {fl[-1]:.0f} | poor(<q90) {sum(x<fl[int(.9*len(fl))] for x in g)/n:.2f} | risk {st.mean(r):.3f} avg {sum(map(sum,R))/n/n:.2f} | corr {cor:+.2f}")
