import os,sys,csv,random,subprocess,concurrent.futures as cf,time,pathlib,tempfile,math,statistics as st
from pathlib import Path
base=Path(os.environ.get('BINDIR','/tmp/ic26'))
def bench(out,tl,arms,seeds,inputs):
    assert {'v20','v25'} <= set(arms.split(','))
    rng=random.Random(21612)
    jobs=[]
    for inst in inputs:
        for seed in seeds.split(','):
            names=arms.split(',')
            rng.shuffle(names)
            jobs.extend((inst,seed,arm) for arm in names)
    def run(job):
        inst,seed,arm=job
        path=Path(inst)
        b,*params=arm.split(':')
        with tempfile.NamedTemporaryFile() as f,open(inst) as fi:
            t=time.monotonic()
            env=dict(os.environ,ROUTE_RNG=seed,**dict(x.split('=') for x in params))
            if tl!="full": env["ROUTE_TL"]=str(float(tl)*float(env.get("DOSE",1)))
            else: env.pop('ROUTE_TL',None)
            p=subprocess.run([base/b],env=env,stdin=fi,stdout=f,stderr=subprocess.PIPE,timeout=18)
            dt=time.monotonic()-t
            score=subprocess.run([base/'score',inst,f.name],capture_output=True,text=True)
            target=base/'mapped'/(path.stem+'_'+path.parent.name+'_'+arm+'.out')
            target.write_text(Path(f.name).read_text())
            d=dict(x.split(': ',1) for x in score.stdout.splitlines())
            c,B=d.get('cost','0 / 1').split(' / ')
            return [arm,path.parent.name,path.name,seed,d.get('points',0),int(d.get('valid')=='yes'),round(dt,4),c,B,d.get('gain',''),d.get('risk',''),p.stderr.decode().strip()[:300]]
    with cf.ThreadPoolExecutor(max_workers=min(8,int(os.environ.get("WORKERS","8")))) as pool,open(out,'w') as f:
        w=csv.writer(f);w.writerow('arm family file seed points valid time cost B G E log'.split())
        for row in pool.map(run,jobs):
            w.writerow(row);f.flush()
            if not row[5]:print(row)
if __name__=='__main__':bench(*sys.argv[1:5],sys.argv[5:])
