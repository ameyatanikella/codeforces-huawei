"""hyper.py DIR SEED COUNT : plain random cases, each with its own randomly drawn shape (sizes as on the judge)"""
import sys,os,random,json
from plain import B,made
from concurrent.futures import ProcessPoolExecutor
SZ=[335,335,335,406,406,434,497,497,497,497,497,387,387,332,240,450,493,478,478,424,311,181]
def shape(r):
    return dict(gexp=r.choice([1,1,1.5,2,3]),gscale=r.choice([1,1,.6]),win=r.choice([.12,.25,.45,.45,1.]),edges=r.choice([0,.5,1,1,2,4,8]),span=r.choice([0,0,0,40]),
      hnoise=r.choice([99,99,2,.5]),slack=r.choice([1.05,1.12,1.2,1.3,1.5]),omax=r.choice([3000,3000,50000]),pin=r.choice([200,200,10000]),qmax=r.choice([100,100,50]),
      L0=r.choice([2000,200000]),rcorr=r.choice([0,0,0,.5]),pinlog=r.choice([0,0,1]),free=r.choice([0,0,.3]))
def one(a):
    d,i,seed=a;r=random.Random(f'{seed}/{i}');n=r.choice(SZ)
    for k in range(20):
        p=shape(r)
        try:t=made(n,seed*1000+i*37+k,B|p)[0];break
        except ValueError:pass
    open(f'{d}/h{i:03d}_N{n}.in','w').write(t);return i,n,p
if __name__=='__main__':
    d=sys.argv[1];os.makedirs(d,exist_ok=True)
    with ProcessPoolExecutor(6) as ex:R=list(ex.map(one,[(d,i,int(sys.argv[2])) for i in range(int(sys.argv[3]))]))
    json.dump({f'h{i:03d}':dict(n=n,**p) for i,n,p in R},open(d+'/shapes.json','w'));print(len(R),'cases in',d)
