# overlap per position when each agent may only stray from its cheapest place by D edge-units, given the curves of a good route;
# and how far the agents of that good route really stray
import glob,os,sys
from concurrent.futures import ProcessPoolExecutor
C='/Users/ameya/Downloads/files/bin/cf_local/cases/pA/'
def f(a):
    c,rf=a
    t=open(c).read().split();N=int(t[0]);L0=int(t[1]);B=int(t[2]);p=3
    q=[float(t[p+4*i]) for i in range(N)];o=[int(t[p+4*i+1]) for i in range(N)];pi=[int(t[p+4*i+2]) for i in range(N)];p+=4*N
    S=p;p+=2*N*N;M=int(t[p]);p+=1
    E=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(M)];p+=2*M
    lo=[int(t[p+2*i])-1 for i in range(N)];hi=[int(t[p+2*i+1])-1 for i in range(N)]
    s=[[] for _ in range(N)];d=[0]*N
    for a,b in E:s[a].append(b);d[b]+=1
    od=[i for i in range(N) if d[i]==0]
    for x in od:
        for y in s[x]:
            lo[y]=max(lo[y],lo[x]+1);d[y]-=1
            if d[y]==0:od.append(y)
    for x in reversed(od):
        for y in s[x]:hi[x]=min(hi[x],hi[y]-1)
    r=[int(x)-1 for x in open(rf).read().split()][-N:]
    G=sum(float(t[S+r[k-1]*N+r[k]]) for k in range(1,N));u=(sum(q)+G)/100/B
    T=[0]*(N+1);Q=[0]*(N+1)
    for k in range(N):T[k+1]=T[k]+o[r[k]]
    for k in range(N-1,-1,-1):Q[k]=Q[k+1]+pi[r[k]]
    pos=[0]*N
    for k in range(N):pos[r[k]]=k
    def K(l,h):
        v=[0]*(N+1)
        for j in range(N):v[l[j]]+=1;v[h[j]+1]-=1
        m=x=0
        for k in range(N):x+=v[k];m=max(m,x)
        return m
    out=[K(lo,hi)];dev=[]
    P=[]
    for j in range(N):
        c_=[u*(pi[j]*T[k]+o[j]*Q[k+1]) for k in range(lo[j],hi[j]+1)];m=min(c_);P.append((c_,m));dev.append(c_[pos[j]-lo[j]]-m)
    for D in (4,2,1,.5,.25):
        l=[];h=[]
        for j in range(N):
            c_,m=P[j];ok=[k for k in range(len(c_)) if c_[k]-m<=D];l.append(min(lo[j]+ok[0],pos[j]));h.append(max(lo[j]+ok[-1],pos[j]))
        out.append(K(l,h))
    dev.sort()
    return os.path.basename(c)[:-3],out,[dev[int(N*x)] for x in (.5,.8,.9,.95,.99)]+[dev[-1]]
if __name__=='__main__':
    js=[]
    for rf in sorted(glob.glob('long/*.crowd8')):
        b=os.path.basename(rf).split('.')[0];js.append((C+b+'.in',rf))
    print('case | overlap: hard windows, then straying at most 4 2 1 .5 .25 | straying in the good route: 50% 80% 90% 95% 99% max')
    with ProcessPoolExecutor(3) as ex:
        for n,o,d in ex.map(f,js):print(n,o,' '.join('%.2f'%x for x in d))
