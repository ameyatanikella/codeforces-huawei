# Instance + route helpers (numpy). load(path) -> dict; evaluate(inst, order) -> dict
import numpy as np
def load(path):
    tok=open(path).read().split(); it=iter(tok)
    n=int(next(it)); L0=int(next(it)); B=int(next(it))
    Q=np.zeros(n); O=np.zeros(n,dtype=np.int64); PIN=np.zeros(n,dtype=np.int64); POUT=np.zeros(n,dtype=np.int64)
    for i in range(n):
        Q[i]=float(next(it)); O[i]=int(next(it)); PIN[i]=int(next(it)); POUT[i]=int(next(it))
    S=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    R=np.array([float(next(it)) for _ in range(n*n)]).reshape(n,n)
    m=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    W=[(int(next(it)),int(next(it))) for _ in range(n)]
    return dict(n=n,L0=L0,B=B,Q=Q,O=O,PIN=PIN,POUT=POUT,S=S,R=R,E=E,W=W)
def route(path):
    return [int(x)-1 for x in open(path).read().split()]
def evaluate(I,order):
    n=I['n']; ctx=I['L0']; c=0
    for a in order:
        c+=int(I['PIN'][a])*ctx+int(I['POUT'][a])*int(I['O'][a]); ctx+=int(I['O'][a])
    o=np.array(order); G=I['S'][o[:-1],o[1:]].sum(); E=I['R'][o[:-1],o[1:]].sum()
    qs=I['Q'].sum(); up=qs+100*(n-1)
    pts=100*(qs+G)/up*np.exp(-c/I['B'])*np.exp(-0.002*E)
    F=np.log(qs+G)-c/I['B']-0.002*E
    return dict(cost=c,G=G,E=E,pts=pts,F=F,cB=c/I['B'])
