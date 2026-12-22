import subprocess as sp,os,sys
from concurrent.futures import ThreadPoolExecutor as T
import numpy as np
C='../../../bin/cf_local/cases/'
def load(c):
    x=open(C+c).read().split();N,L0,B=int(x[0]),int(x[1]),int(x[2]);p=3
    A=np.array(x[p:p+4*N],float).reshape(N,4);p+=4*N
    S=np.array(x[p:p+N*N],float).reshape(N,N);p+=N*N;R=np.array(x[p:p+N*N],float).reshape(N,N);return N,L0,B,A,S,R
def ev(D,r):
    N,L0,B,A,S,R=D;Q,O,I,U=A.T;t=np.concatenate([[0],np.cumsum(O[r])[:-1]]);co=(I*L0+O*U).sum()+(t*I[r]).sum()
    g=S[r[:-1],r[1:]].sum();e=R[r[:-1],r[1:]].sum();q=(Q.sum()+100*g if S.max()<=1.01 else Q.sum()+g)/(Q.sum()+100*(N-1));return q,co/B,e
for c in sys.argv[2].split(','):
    D=load(c);N=D[0]
    def run(s): return np.array([int(v)-1 for v in sp.run(['./base_emu'],stdin=open(C+c),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL=sys.argv[1],ROUTE_RNG=str(s))).stdout.split()])
    with T(9) as ex: P=list(ex.map(run,range(200,218)))
    E=[ev(D,r) for r in P];sc=np.array([100*q*np.exp(-k-.002*e) for q,k,e in E]);o=np.argsort(-sc)
    pos=np.array([np.argsort(r) for r in P]);nx=[set(zip(r[:-1],r[1:])) for r in P]
    b=o[0];print(c)
    for i in o: print('  %.3f q %.4f cost/B %.4f risk %.2f | vs best: rank corr %+.3f shared links %.2f'%(sc[i],E[i][0],E[i][1],E[i][2],np.corrcoef(pos[i],pos[b])[0,1],len(nx[i]&nx[b])/(N-1)))
