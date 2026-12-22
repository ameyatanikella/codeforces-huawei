import csv,sys,re
import numpy as np
src=open('doe.py').read();K=eval(src[src.index('K=dict')+2:src.index('\ndef main')]);ks=list(K)
rows=[r for r in csv.reader(open(f'runs/{sys.argv[1]}.csv')) if len(r)==3+len(ks) and float(r[2])>0]
fams=sorted({r[0] for r in rows});out={}
for f in fams+['ALL']:
    R=[r for r in rows if f in(r[0],'ALL')];y=np.array([float(r[2]) for r in R]);c=[r[1] for r in R];cu=sorted(set(c))
    X=np.array([[int(v)-1 for v in r[3:]] for r in R],float);D=np.array([[a==b for b in cu] for a in c],float)
    A=np.hstack([X,X**2,D]);# robust: drop outliers
    w=np.ones(len(y),bool)
    for _ in range(3):
        b,*_r=np.linalg.lstsq(A[w],y[w],rcond=None);e=y-A@b;s=np.std(e[w]);w=abs(e)<3.5*s
    dof=max(1,w.sum()-A.shape[1]);cov=np.linalg.pinv(A[w].T@A[w])*(e[w]**2).sum()/dof
    p=len(ks);out[f]=(b[:p],np.sqrt(np.diag(cov))[:p],b[p:2*p],np.sqrt(np.diag(cov))[p:2*p],s,len(y))
print('resid sd / n:',' '.join(f'{f}:{out[f][4]:.3f}/{out[f][5]}' for f in out))
print('|knob|'+'|'.join(out)+'|')
for i,k in enumerate(ks):
    print(f'|{k}|'+'|'.join((lambda lo,hi,sl,sh:f"{lo*1000:+.0f}{'*' if abs(lo)>2.5*sl else ''} {hi*1000:+.0f}{'*' if abs(hi)>2.5*sh else ''}")(o[2][i]-o[0][i],o[2][i]+o[0][i],np.hypot(o[1][i],o[3][i]),np.hypot(o[1][i],o[3][i])) for o in out.values())+'|')
