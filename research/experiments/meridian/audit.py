from panel import *
import hashlib, math, re
from datetime import datetime
def test(exe, group, tl, mode,workers=5):
    files=sorted(cases(group))
    outdir=B/('check_'+exe);outdir.mkdir(exist_ok=True)
    def one(job):
        i,path=job
        out=outdir/(path.parent.name+'_'+path.stem+'.out')
        env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=str(73174123+i),TRIAL=mode.split(',')[i%len(mode.split(','))])
        with path.open() as fi,out.open('w') as fo:
            p=sp.run([B/exe],env=env,stdin=fi,stdout=fo,stderr=sp.PIPE,timeout=7)
        q=sp.run([B/'scorer',path,out],capture_output=True,text=True)
        if p.returncode or q.returncode:
            print(path,exe,p.returncode,p.stderr[:650],q.stdout)
            return False
        return True
    with concurrent.futures.ThreadPoolExecutor(workers)as pool:ok=sum(pool.map(one,enumerate(files)))
    print('checked',exe,ok,'/',len(files),flush=True)
    assert len(files)==ok and ok>0
def release(exe):
    from gate import hold
    with hold():return verify_full(exe)
def verify_full(exe):
    h=hashlib.sha256(Path('versions/compact',exe+'.cpp').read_bytes()).hexdigest()
    files=sorted(cases('ex:all,tests:all,tests_hard:all,tests_fp:all,lagoon:1:0:8,canyon:1:0:8'))
    test(exe,'ex:all,tests:all,tests_hard:all,tests_fp:all,lagoon:1:0:8,canyon:1:0:8','.22','0',6)
    largest=max(files,key=lambda p:p.stat().st_size)
    env=dict(os.environ)
    for k in ('ROUTE_TL','ROUTE_RNG','TRIAL'):env.pop(k,None)
    with largest.open() as f,(B/(exe+'.out')).open('w')as o:
        p=sp.run(['/usr/bin/time','-l',B/exe],stdin=f,stdout=o,stderr=sp.PIPE,env=env,text=True,check=True,timeout=14)
    score=sp.check_output([B/'scorer',largest,B/(exe+'.out')],text=True)
    ram=int(re.search(r'(\d+)\s+maximum resident set size',p.stderr)[1])
    t=float(re.search(r'([\d.]+)\s+real',p.stderr)[1])
    n=Path('versions/compact',exe+'.cpp').read_bytes()
    assert ram<256*2**20 and len(n)+n.count(b'\n')<=65536
    a=[exe,len(files),len(n)+n.count(b'\n'),t,ram,largest,score.split()[-1],h]
    print(*a,flush=True)
    with (D/'smoke.tsv').open('a')as f:print(*a,sep='\t',file=f)
if __name__=='__main__':
 if len(sys.argv)==2:release(sys.argv[1])
 else:test(*sys.argv[1:])
