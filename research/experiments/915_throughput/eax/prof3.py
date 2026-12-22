# prof3.py CASEGLOB BIN "ENV" : average loss of the search against Crowd by tenth of the route (thousandths of F)
import sys,os,glob,subprocess as sp
from concurrent.futures import ProcessPoolExecutor
from prof2 import load
C='/Users/ameya/Downloads/files/bin/cf_local/cases/';SC='/private/tmp/claude-501/s/648241982013/scratchpad/'
def one(a):
    c,b,k=a;n=os.path.basename(c)[:-3];f=f'wr/{n}.crowd1'
    if not os.path.exists(f):open(f,'wb').write(sp.run(['./g_crowd'],stdin=open(c),capture_output=True,env=dict(os.environ,ROUTE_TL='1.26')).stdout)
    out=sp.run([b,c,'/dev/null'],capture_output=True,env=dict(os.environ,**dict(x.split('=') for x in k.split()))).stdout.decode()
    C_,N,L0,B,q,o,pi,S,R=None,*load(c)
    r1=[int(x)-1 for x in open(f).read().split()][-N:];r2=[int(x)-1 for x in out.split()][-N:]
    if len(r2)<N:return n,None
    G=sum(S[r1[k-1]][r1[k]] for k in range(1,N))+sum(q);v=[]
    def cost(r):
        T=L0;x=0;w=[]
        for j in r:x+=T*pi[j];T+=o[j];w.append(x/B)
        return w
    c1,c2=cost(r1),cost(r2)
    for s in range(10):
        a_=max(1,s*N//10);e=(s+1)*N//10
        f_=lambda r,cc:sum(S[r[k-1]][r[k]] for k in range(a_,e))/G*1000-sum(R[r[k-1]][r[k]] for k in range(a_,e))*2-(cc[e-1]-(cc[a_-1] if s else 0))*1000
        v.append(f_(r2,c2)-f_(r1,c1))
    return n,v
if __name__=='__main__':
    cs=[c for g in sys.argv[1].split(',') for c in sorted(glob.glob(C+g))]
    with ProcessPoolExecutor(12) as ex:R=list(ex.map(one,[(c,sys.argv[2],sys.argv[3]) for c in cs]))
    R=[x for x in R if x[1]]
    if len(sys.argv)>4:
        for n,v in R:print(n[:9].ljust(9),' '.join(f'{x:+6.1f}' for x in v),f' sum {sum(v):+.1f}')
    m=[sum(v[i] for n,v in R)/len(R) for i in range(10)];print('mean     ',' '.join(f'{x:+6.1f}' for x in m),f' sum {sum(m):+.1f}  ({len(R)} cases)')
