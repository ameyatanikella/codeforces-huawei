"""Do better routes resemble the ranks in a different walk more closely?"""
import csv
import collections as co
import statistics as st
import math
import os
import hashlib
import struct
import itertools
from pathlib import Path

D=Path(os.environ["D"])

def sample(path,n,k=40):
    with path.open("rb") as src:
        rows,=struct.unpack("<i",src.read(4))
        assert 0<rows<=1540
        for j in range(k):
            src.seek(4+1010*int((j+.5)/k*rows))
            yield struct.unpack("<"+"h"*n,src.read(2*n))

def order(path,ref):
    data=path.read_bytes()
    assert hashlib.sha256(data).hexdigest()==ref
    return [int(x)-1 for x in data.split()]

def coords(hist,n):
    p=[0.]*n;q=[0.]*n
    contacts=co.Counter()
    for row in hist:
        for j,a in enumerate(row):
            p[a]+=j;q[a]+=j*j
            if j: contacts[row[j-1],a]+=1
    m=len(hist)
    loc=[x/m for x in p]
    std=[math.sqrt(max(0.,x/m-y*y))for x,y in zip(q,loc)]
    return loc,std,contacts

def loss(path,params):
    loc,std,counts=params
    v=[(j-loc[a])**2 for j,a in enumerate(path)]
    n=len(v)
    # An average over every interior cut of the exposure of the leading set
    # is half the squared rank error up to a constant shared by all orders.
    return dict(raw=sum(v)/(2*n),balanced=sum(x/(5+std[a]) for x,a in zip(v,path))/(2*n),
          standardized=sum(x/(9+std[a]**2) for x,a in zip(v,path))/(2*n),
          logloss=sum(math.log1p(x/(9+std[a]**2))for x,a in zip(v,path))/n,
          contact=-sum(math.log1p(counts[t])for t in zip(path,path[1:]))/n)

def rows():
    root=D/'vault1'
    scores=co.defaultdict(dict)
    for r in csv.DictReader(open('vault1.csv')):
        k=r['file'];arm=r['arm']
        if arm in ('v27b','v36','counter') and int(k.split('_N')[1])>=200:
            assert r['valid']=='1'
            scores[k][arm]=(float(r['points']),order(root/(k+'_'+arm+'.out'),r['sha256']))
    for k,runs in sorted(scores.items()):
        n=int(k.split('_N')[1])
        data=list(sample(root/(k+'.bin'),n))
        for epoch,h in [('early',data[:20]),('late',data[20:]),('all',data)]:
            par=coords(h,n)
            costs={arm:loss(x,par) for arm,(_,x)in runs.items()}
            for a,b in itertools.combinations(sorted(runs),2):
                d=runs[a][0]-runs[b][0]
                if abs(d)<1e-9:continue
                if d<0:a,b=b,a
                yield dict(file=k,profile=int(k.split('_')[1]),epoch=epoch,strong=a,weak=b,gain=abs(d),
                         **{m:costs[b][m]-costs[a][m] for m in costs[a]})

def analyze(data):
    print('epoch measure distinct mean agreement family_se weighted_acc')
    for epoch in ['early','late','all']:
        sub=[r for r in data if r['epoch']==epoch]
        for key in list(sub[0])[6:]:
            by=co.defaultdict(list)
            for r in sub:by[r['profile']].append((r[key]>0)+.5*(r[key]==0))
            m=[st.fmean(g)for g in by.values()]
            print(epoch,key,len(sub),*(round(x,5)for x in (st.fmean(r[key] for r in sub),st.fmean(m),st.stdev(m)/math.sqrt(len(m)),sum(r['gain']*((r[key]>0)+.5*(r[key]==0))for r in sub)/sum(r['gain']for r in sub))))
if __name__=='__main__':
    data=list(rows());analyze(data)
    with open('cfstat/ranktest.csv','w',newline='')as h:
        w=csv.DictWriter(h,list(data[0]));w.writeheader();w.writerows(data)
