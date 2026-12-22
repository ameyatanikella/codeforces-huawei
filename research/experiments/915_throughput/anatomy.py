import glob,re,os,sys,math,subprocess as sp
S='/private/tmp/claude-501/s/648241982013/scratchpad/m_'
C='/Users/ameya/Downloads/files/bin/cf_local/cases/riffle6915/'
def load(f):
    t=open(f).read().split();n=int(t[0]);L0=int(t[1]);B=int(t[2]);p=3
    Q=[];O=[];I=[];U=[]
    for i in range(n):Q.append(float(t[p]));O.append(int(t[p+1]));I.append(int(t[p+2]));U.append(int(t[p+3]));p+=4
    G=[list(map(float,t[p+i*n:p+i*n+n])) for i in range(n)];p+=n*n
    R=[list(map(float,t[p+i*n:p+i*n+n])) for i in range(n)];p+=n*n
    M=int(t[p]);p+=1;E=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(M)];p+=2*M
    W=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(n)]
    return n,L0,B,Q,O,I,U,G,R,E,W
for fam in sys.argv[1:]:
    f=glob.glob(C+fam+'_s02*.in')[0];n,L0,B,Q,O,I,U,G,R,E,W=load(f);qs=sum(Q)
    def ev(p):
        c=L0;cost=0
        for a in p:cost+=I[a]*c+U[a]*O[a];c+=O[a]
        g=sum(G[a][b] for a,b in zip(p,p[1:]));r=sum(R[a][b] for a,b in zip(p,p[1:]))
        return math.log(qs+g),cost/B,.002*r
    b=os.path.basename(f)[:-3]
    sols={os.path.basename(x)[len('m_'+b)+1:]:[int(v)-1 for v in open(x).read().split()] for x in glob.glob(S+b+'_*')}
    val={k:sum(z*s for z,s in zip(ev(p),(1,-1,-1))) for k,p in sols.items()}
    best=max(val,key=val.get);A=sols[best];pa={v:i for i,v in enumerate(A)};na={a:c for a,c in zip(A,A[1:])}
    print(fam,'n',n,'best',best,'F %.5f'%val[best],'parts logQ %.4f cost %.4f risk %.4f'%ev(A))
    slack=sum(1 for i,v in enumerate(A) if i==W[v][0] or i==W[v][1]);print('  at window edge',slack)
    for k in ['L1_1','L1_2','L8_1','d0','d1']:
        p=sols[k];pos={v:i for i,v in enumerate(p)}
        com=sum(1 for a,c in zip(p,p[1:]) if na.get(a)==c)
        s1=set();s2=set();cuts=0;x=set()
        for i in range(n-1):
            for q in (p[i],A[i]):
                if q in x:x.remove(q)
                else:x.add(q)
            cuts+=not x
        d=[abs(pa[v]-pos[v]) for v in range(n)];d.sort()
        e1,e2=ev(p),ev(A)
        # displaced after removing common block shift
        print(f"  {k:5s} dF {val[k]-val[best]:+.5f} (link {e1[0]-e2[0]:+.4f} cost {-(e1[1]-e2[1]):+.4f} risk {-(e1[2]-e2[2]):+.4f}) common links {com}/{n-1} equal-prefix cuts {cuts} |dpos| med {d[n//2]} p90 {d[9*n//10]} max {d[-1]}")
