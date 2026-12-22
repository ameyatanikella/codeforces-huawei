import sys,glob,subprocess as sp,re
H='/Users/ameya/Downloads/files/bin/cf_local/cases/zT/'
def load(c):
    t=iter(open(H+c+'.in').read().split());N=int(next(t));L0=int(next(t));B=int(next(t))
    A=[(float(next(t)),int(next(t)),int(next(t)),int(next(t))) for _ in range(N)]
    S=[[float(next(t)) for _ in range(N)] for _ in range(N)];R=[[float(next(t)) for _ in range(N)] for _ in range(N)]
    M=int(next(t));P=[(int(next(t))-1,int(next(t))-1) for _ in range(M)];W=[(int(next(t))-1,int(next(t))-1) for _ in range(N)]
    return N,L0,B,A,S,R,P,W
def pts(c,f):return float(re.search(r'points: (\S+)',sp.run(['/Users/ameya/Downloads/files/bin/scorer',H+c+'.in',f],capture_output=True,text=True).stdout)[1])
for c in sys.argv[1:]:
    N,L0,B,A,S,R,P,W=load(c);F=sorted(glob.glob(f'zsol/{c}.*'));Q=[[int(x)-1 for x in open(f).read().split()] for f in F];p=[pts(c,f) for f in F]
    print(c,'points',[round(x,3) for x in p])
    def parts(q):
        g=sum(S[a][b] for a,b in zip(q,q[1:]));e=sum(R[a][b] for a,b in zip(q,q[1:]));t=L0;co=0
        for v in q:co+=t*A[v][2]+A[v][1]*A[v][3];t+=A[v][1]
        return round(g,1),round(e,2),round(co/B,4)
    print(' G,E,C/B',[parts(q) for q in Q])
    o=max(range(len(F)),key=lambda i:p[i]);a=Q[o]
    for i,b in enumerate(Q):
        if i==o:continue
        sa={x:y for x,y in zip(a,a[1:])};pb={v:k for k,v in enumerate(b)};pa={v:k for k,v in enumerate(a)}
        com=sum(1 for x,y in zip(b,b[1:]) if sa.get(x)==y)
        # maximal shared blocks
        blocks=[];cur=[b[0]]
        for x,y in zip(b,b[1:]):
            if sa.get(x)==y:cur.append(y)
            else:blocks.append(cur);cur=[y]
        blocks.append(cur)
        disp=sorted(abs(pa[v]-pb[v]) for v in range(N))
        pre=set();cuts=0;sx=set();sy=set();D=0
        for k in range(N):
            for v,(u) in ((a[k],0),(b[k],1)):
                if v in pre:pre.discard(v)
                else:pre.add(v)
            cuts+=not pre
        print(f'  vs {p[i]:.3f}: shared links {com}/{N-1}, blocks {len(blocks)}, displacement median {disp[N//2]}, 75% {disp[3*N//4]}, 90% {disp[9*N//10]}, equal-prefix cuts {cuts}')
