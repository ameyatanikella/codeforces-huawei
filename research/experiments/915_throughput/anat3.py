import sys,glob,re,os,math
C='/Users/ameya/Downloads/files/bin/cf_local/cases/'; S='/private/tmp/claude-501/s/648241982013/scratchpad/'
def load(f):
    t=open(f).read().split();N=int(t[0]);L0=int(t[1]);B=int(t[2]);k=3
    Q=[];O=[];PI=[];PO=[]
    for i in range(N): Q.append(float(t[k]));O.append(int(t[k+1]));PI.append(int(t[k+2]));PO.append(int(t[k+3]));k+=4
    a=list(map(float,t[k:k+2*N*N]));k+=2*N*N
    M=int(t[k]);k+=1;E=[(int(t[k+2*i])-1,int(t[k+2*i+1])-1) for i in range(M)];k+=2*M
    W=[(int(t[k+2*i])-1,int(t[k+2*i+1])-1) for i in range(N)]
    return N,L0,B,Q,O,PI,PO,a[:N*N],a[N*N:],E,W
def ev(I,p):
    N,L0,B,Q,O,PI,PO,SS,R,E,W=I
    G=Er=0;cx=L0;c=0
    for k,v in enumerate(p):
        if k: G+=SS[p[k-1]*N+v];Er+=R[p[k-1]*N+v]
        c+=cx*PI[v]+O[v]*PO[v];cx+=O[v]
    q=sum(Q);F=math.log(max(1,q+G))-c/B-.002*Er
    return math.log(q+G),c/B,.002*Er,F,100*math.exp(F)/(q+100*(N-1))
mean=lambda v:sum(v)/len(v)
def sd(v): m=mean(v);return (sum((x-m)**2 for x in v)/max(1,len(v)-1))**.5
def cor(a,b): x,y=mean(a),mean(b);return sum((p-x)*(q-y) for p,q in zip(a,b))/max(1e-30,(len(a)-1)*sd(a)*sd(b))
if __name__=='__main__':
    c=sys.argv[1]
    f=glob.glob(C+'relay1_fresh/'+c+'_s00*')[0];b=os.path.basename(f)[:-3];I=load(f);N=I[0]
    rs={}
    for o in glob.glob(S+'*_'+b+'_*.out'):
        n=os.path.basename(o)
        if not re.match(r'(int1|deep64|knob8)_',n):continue
        p=[int(x)-1 for x in open(o).read().split()]
        if len(p)==N: rs[n.replace(b+'_','')[:-4]]=p
    T=sorted(((ev(I,p),n) for n,p in rs.items()),key=lambda x:-x[0][4])
    w=sorted((h-l)/N for l,h in I[10])
    out=[f'== {c} N={N} prec={len(I[9])} width/N q10..q90 {[round(w[int(q*N)],2) for q in (.1,.25,.5,.75,.9)]} routes {len(T)}']
    X=list(zip(*[t[0] for t in T]));pt=X[4]
    out.append('sd: logG %.5f cost %.5f E %.5f F %.5f pts %.4f | corr with pts logG %.2f cost %.2f E %.2f'%(*[sd(x) for x in X],cor(X[0],pt),cor(X[1],pt),cor(X[2],pt)))
    P=[rs[n] for _,n in T];m=len(P);pos=[];nx=[]
    for p in P:
        q=[0]*N;s=[-1]*N
        for k,v in enumerate(p):
            q[v]=k
            if k+1<N:s[v]=p[k+1]
        pos.append(q);nx.append(s)
    D=[[mean([abs(x-y) for x,y in zip(pos[i],pos[j])]) for j in range(m)] for i in range(m)]
    L=[[mean([x==y for x,y in zip(nx[i],nx[j])]) for j in range(m)] for i in range(m)]
    k=max(3,m//4);top=range(k);bot=range(m-k,m);al=range(m)
    off=lambda A,a:mean([A[i][j] for i in a for j in a if i<j]);tb=lambda A:mean([A[i][j] for i in top for j in bot])
    out.append('mean|dpos| all %.1f top %.1f bottom %.1f t-b %.1f ; links shared all %.2f top %.2f bottom %.2f t-b %.2f'%(off(D,al),off(D,top),off(D,bot),tb(D),off(L,al),off(L,top),off(L,bot),tb(L)))
    out.append('pts:dpos/links to best: '+' '.join(f'{pt[i]:.3f}:{D[0][i]:.0f}/{L[0][i]:.2f}' for i in range(0,m,max(1,m//12))))
    out.append('best '+T[0][1]+' worst '+T[-1][1])
    print('\n'.join(out))
