# section by section: link value (gain and risk, in points-equivalent units) of two routes
import sys,os
C='/Users/ameya/Downloads/files/bin/cf_local/cases/pA/'
def load(c):
    t=open(c).read().split();N=int(t[0]);L0=int(t[1]);B=int(t[2]);p=3
    q=[float(t[p+4*i]) for i in range(N)];o=[int(t[p+4*i+1]) for i in range(N)];pi=[int(t[p+4*i+2]) for i in range(N)];p+=4*N
    S=[[float(x) for x in t[p+i*N:p+i*N+N]] for i in range(N)];p+=N*N
    R=[[float(x) for x in t[p+i*N:p+i*N+N]] for i in range(N)]
    return N,L0,B,q,o,pi,S,R
def route(f,N):return [int(x)-1 for x in open(f).read().split()][-N:]
for b in (sys.argv[1:] if __name__=="__main__" else []):
    N,L0,B,q,o,pi,S,R=load(C+b+'.in');r1=route(f'long/{b}.crowd8',N);r2=route(f'wr/{b}.w30',N)
    G=sum(S[r1[k-1]][r1[k]] for k in range(1,N))+sum(q);out=[]
    for r in (r1,r2):
        v=[];n=10
        for s in range(n):
            a=max(1,s*N//n);e=(s+1)*N//n
            v.append((sum(S[r[k-1]][r[k]] for k in range(a,e))/G*1000,sum(R[r[k-1]][r[k]] for k in range(a,e))*2))
        out.append(v)
    print(b,'loss of the new search against Crowd by tenth of the route (thousandths of F; negative = worse): gain, risk')
    print('  gain',' '.join(f'{y[0]-x[0]:+6.1f}' for x,y in zip(*out)),'  sum %+.1f'%sum(y[0]-x[0] for x,y in zip(*out)))
    print('  risk',' '.join(f'{x[1]-y[1]:+6.1f}' for x,y in zip(*out)),'  sum %+.1f'%sum(x[1]-y[1] for x,y in zip(*out)))
