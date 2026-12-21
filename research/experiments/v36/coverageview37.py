"""How often a past move can be expressed with queues chosen blind to that move."""
import os,csv,collections as c,statistics as st,sys,concurrent.futures,subprocess
from pathlib import Path
D=Path(os.environ["D"])
dest=Path('../v37/coverage.csv')
cols='index freq left span gain pieces minimum tracks style exact available visited possible included fit states miss right'.split()
def sample(p):
    s=p.stem
    with (D/s.split('_')[0]/(s+'.in')).open('rb')as inp:
        out=subprocess.run([D/'coverage37',D/'ranks1'/(s+'_trellis:ROWS=1680.out'),D/'ledger'/(s+'_trellis:ROWS=1680:BEG=.28.bin'),p],stdin=inp,capture_output=True,text=True,timeout=60,check=True)
    return [[s]+l.split()for l in out.stdout.splitlines()]
def build():
    with concurrent.futures.ThreadPoolExecutor(max_workers=min(4,int(os.getenv('WORKERS','4'))))as ex,dest.open('w',newline='')as fp:
        w=csv.writer(fp);w.writerow(['file']+cols)
        for a in ex.map(sample,sorted((D/'tutor').glob('*.paths'))):w.writerows(a)
def report():
    groups=c.defaultdict(list)
    for r in csv.DictReader(dest.open()):
        g=(int(r['tracks']),int(r['exact']),int(r['style']))
        groups[g].append({k:float(r[k])for k in cols})
    print('Options per interval: 48. tracks exactCuts grouping ideal split reached any states')
    with Path('../v37/coverage_summary.csv').open('w',newline='')as out:
        w=csv.writer(out);w.writerow('tracks exactCuts style count ideal cut reachable reached any states'.split())
        for g,b in sorted(groups.items()):
            assert len(b)==646,len(b)
            wt=sum(r['gain']for r in b)
            avg=lambda f:sum(r['gain']*f(r)for r in b)/wt
            a=[avg(lambda r:r['minimum']<=g[0]),avg(lambda r:r['included']/48),avg(lambda r:r['possible']/48),avg(lambda r:r['visited']/48),avg(lambda r:r['visited']>0),avg(lambda r:r['states']/max(r['included'],1))]
            print(*g,*[round(z,4)for z in a])
            w.writerow([*g,len(b),*a])
if __name__=='__main__':
    if '--read' not in sys.argv:build()
    report()
