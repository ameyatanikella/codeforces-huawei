import sys,os,glob,json,numpy as np
from pathlib import Path
out={}
for d in ('c1/hard','c1/fp','c3/mixed','c3/varied'):
    for f in sorted(glob.glob(d+'/*.in')):
        tok=open(f).read().split(); n=int(tok[0]); L0=int(tok[1]); B=int(tok[2])
        a=np.array(tok[3:3+4*n],dtype=float).reshape(n,4)
        off=3+4*n
        S=np.array(tok[off:off+n*n],dtype=float).reshape(n,n); off+=n*n
        R=np.array(tok[off:off+n*n],dtype=float).reshape(n,n); off+=n*n
        m=int(tok[off]); off+=1+2*m
        W=np.array(tok[off:off+2*n],dtype=float).reshape(n,2)
        np.fill_diagonal(S,np.nan); np.fill_diagonal(R,np.nan)
        rowmax=np.nanmax(S,1); rowmean=np.nanmean(S,1)
        sp=float(np.mean(rowmean/np.maximum(rowmax,1e-9)))
        top5=np.sort(np.nan_to_num(S,nan=-1),1)[:,-5:].mean(1)
        out[(d.split('/')[1],Path(f).name)]=dict(n=n,sp=sp,top5=float(np.mean(top5)),smean=float(np.nanmean(S)),rmean=float(np.nanmean(R)),wid=float(np.mean(W[:,1]-W[:,0])/n),prec=m/n)
json.dump({'|'.join(k):v for k,v in out.items()},open('feat.json','w'))
print(len(out))
