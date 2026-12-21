"""Independent end-to-end check of parsing, x->y direction, budget, and score."""
import itertools,math,random,tempfile,subprocess,os,sys,csv
from pathlib import Path
base=Path(os.environ.get('BINDIR','/tmp/ic26'))
R=random.Random(263907)
def check(n,r):
    def rows(lst):
        return [k for x in lst for k in x]
    def milli(x):
        return f'{x/1000:.3f}'
    l0=R.choice([1,200000])
    q=[R.choice([0,0,100000,R.randint(1,99999)]) if r%5!=0 else 0 for _ in range(n)]
    o=[R.choice([0,50000,R.randint(1,50000)]) for _ in range(n)]
    w=[R.choice([1,10000,R.randint(1,10000)]) for _ in range(n)]
    z=[R.randint(1,10000) for _ in range(n)]
    g=[[R.randint(0,100000) if i!=j and r%7 else 0 for j in range(n)] for i in range(n)]
    e=[[R.randint(0,1000) if i!=j else 0 for j in range(n)] for i in range(n)]
    x=list(range(n));R.shuffle(x)
    arcs=[(i,j) for i,j in itertools.combinations(x,2) if R.random()<(.18 if r%3 else 0)]
    windows=[(R.randint(0,x.index(i)),R.randint(x.index(i),n-1)) if r%3 else (0,n-1) for i in range(n)]
    const=l0*sum(w)+sum(a*b for a,b in zip(o,z))
    def cost(p):
        return const+sum(o[i]*w[j] for i,j in itertools.combinations(p,2))
    B=cost(x)+(0 if r%2 else R.randint(1,2_000_000_000))
    def value(p):
        if sorted(p)!=list(range(n)) or any(p.index(i)>=p.index(j) for i,j in arcs):return -1.
        if any(not windows[i][0]<=k<=windows[i][1] for k,i in enumerate(p)):return -1.
        c=cost(p)
        if c>B:return -1.
        num=sum(q)+sum(g[i][j] for i,j in zip(p,p[1:]));den=sum(q)+100000*(n-1)
        return 100*(num/den if den else 1)*math.exp(-c/B-.000002*sum(e[i][j] for i,j in zip(p,p[1:])))
    best=max(map(value,itertools.permutations(range(n))))
    a=[n,l0,B]+rows(zip(map(milli,q),o,w,z))+list(map(milli,rows(g)))+list(map(milli,rows(e)))+[len(arcs)]+[k+1 for k in rows(arcs)]+[k+1 for k in rows(windows)]
    s=''.join(R.choice([' ','\t','\n','\r\n',' \v','\f'])+str(t) for t in a)
    src.write_text(s)
    for v in ('v20','v25','v26b'):
        p=subprocess.run([base/v],input=s,text=True,capture_output=True,timeout=6,check=True)
        out.write_text(p.stdout)
        if (base/'cuts').is_file() and n>1:
            for f in ['cuts','double']:
                subprocess.run([base/f,out],input=s,text=True,capture_output=True,check=True)
        y=tuple(int(t)-1 for t in p.stdout.split())
        res=subprocess.run([base/'score',src,out],capture_output=True,text=True,check=True)
        info=dict(t.split(': ',1) for t in res.stdout.splitlines())
        assert info['valid']=='yes' and not p.stderr and abs(float(info['points'])-value(y))<6e-10
        assert best-value(y)<1e-9,(n,r,v,best,value(y))
        wr.writerow([r,n,v,best,info['points']])
with tempfile.TemporaryDirectory() as d,open('oracle_b.csv','w') as f:
    wr=csv.writer(f);wr.writerow(['case','n','arm','optimal','scorer'])
    src=Path(d)/'instance';out=Path(d)/'order'
    for r in range(80):check(1+r%8,r)
print('240/240 small outputs valid and optimal to tolerance, scorer matched independent formula')
