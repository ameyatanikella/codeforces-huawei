"""hull.py CASE WORKERS NRUNS SCALE K:W[:SCALE2],... : windows shrunk to the span of positions seen in K earlier routes (+-W), then search again from scratch"""
import sys,os,random
from concurrent.futures import ThreadPoolExecutor
from band import run,score,T
def hullcase(case,routes,w,name):
    t=open(case).read().split('\n');t=t if t[-1] else t[:-1];n=int(t[0].split()[0]);lo=[10**9]*n;hi=[0]*n
    for r in routes:
        for i,u in enumerate(r):lo[u-1]=min(lo[u-1],i+1);hi[u-1]=max(hi[u-1],i+1)
    win=[tuple(map(int,x.split())) for x in t[-n:]];new=[f'{max(l,lo[i]-w)} {min(r,hi[i]+w)}' for i,(l,r) in enumerate(win)]
    p=f'{T}{name}.in';open(p,'w').write('\n'.join(t[:-n]+new)+'\n');return p,sum(min(r,hi[i]+w)-max(l,lo[i]-w)+1 for i,(l,r) in enumerate(win))/sum(r-l+1 for l,r in win)
if __name__=='__main__':
    case=sys.argv[1];W=int(sys.argv[2]);S=int(sys.argv[3]);sc=float(sys.argv[4]);name=os.path.basename(case)[:-3];rng=random.Random(5)
    with ThreadPoolExecutor(W) as ex:
        base=list(ex.map(lambda s:run(case,5000+s*31),range(S)));BY=[score(case,r,f'{name}b{i}') for i,r in enumerate(base)];mb=sum(BY)/S
        if sc==1:R,Y=base,BY
        else:R=list(ex.map(lambda s:run(case,100+s*17,sc),range(S)));Y=[score(case,r,f'{name}h{i}') for i,r in enumerate(R)]
        ro=[[int(x) for x in r.split()] for r in R];print(f'{name}: normal runs mean {mb:.4f} best {max(BY):.4f} of {S}; parents ({sc}x) mean {sum(Y)/S-mb:+.4f} best {max(Y)-mb:+.4f}',flush=True)
        for spec in sys.argv[5].split(','):
            a=spec.split(':');k,w=int(a[0]),int(a[1]);s2=float(a[2]) if len(a)>2 else 1.;jobs=[]
            for g in range(6):
                idx=rng.sample(range(S),k);p,frac=hullcase(case,[ro[i] for i in idx],w,f'{name}_{k}_{w}_{s2}_{g}');jobs.append((p,g,max(Y[i] for i in idx),frac))
            out=list(ex.map(lambda j:run(j[0],777+j[1]*19,s2),jobs));y=[score(case,o,f'{name}c{i}') for i,o in enumerate(out)]
            print(f'  {k} parents +-{w} at {s2}x: child mean {sum(y)/6-mb:+.4f} best {max(y)-mb:+.4f} | vs own best parent {sum(a-j[2] for a,j in zip(y,jobs))/6:+.4f} | space {100*sum(j[3] for j in jobs)/6:.0f}%',flush=True)
