"""Blocked, randomized, independently scored v43 experiments. Run from project root."""
import os, sys, pathlib, subprocess, concurrent.futures as futures, re, random, csv, json, time, statistics as st, math, collections
from pathlib import Path
base=Path('bin/v43_study')
data=Path('research/results/v43')
def competing():
    out=subprocess.check_output(['ps','-Ao','pid,pcpu,comm'],text=True)
    jobs=[]
    for line in out.splitlines()[1:]:
        pid,cpu,exe=line.split(None,2)
        if int(pid)==os.getpid():continue
        if 'v43_study/' in exe:continue
        if (('/cf_local/build/' in exe or '/v36_study/' in exe or re.search(r'(^|/)exp\d+$',exe)) or
           (float(cpu)>62 and 'WindowServer' not in exe and 'ChatGPT.app' not in exe)):
            jobs.append(Path(exe).name)
    return jobs
def parse(arm):
    label,_,params=arm.partition(':')
    env=dict(i.split('=') for i in params.split(',') if i)
    return base/label,env
def run(tag,path,tl,workers,draws,arms):
    assert 0<workers<=9 and arms[:2]==['v38_original','v36d']
    path=Path(path)
    assert all(parse(a)[0].exists() for a in arms)
    def wanted(f):
        if not draws:return True
        index=int(re.search(r'_s(\d+)',f.stem)[1])
        if draws>=100:return index==draws-100
        return index<draws if draws>0 else index>=-draws
    files=sorted(f for f in path.glob('*.in') if wanted(f))
    assert files
    out=base/tag
    out.mkdir(exist_ok=True)
    # Keep first-launch OS checks outside the measurements.
    for cmd in sorted({parse(a)[0] for a in arms}):
        example=Path("research/tests/ex/ex1.in")
        r=subprocess.run([cmd],input=example.read_bytes(),capture_output=True,check=True)
        (out/'warm.out').write_bytes(r.stdout)
        subprocess.run([base/'scorer',example,out/'warm.out'],check=True,capture_output=True)
    fout=data/(tag+'.csv')
    openmode='a' if fout.exists() else 'w'
    done=set()
    if openmode=='a':
        done={q['name'] for q in csv.DictReader(open(fout)) if q['arm']==arms[-1]}
    rnd=random.Random(391919)
    rnd.shuffle(files)
    tasks=[]
    for f in files:
        if f.stem in done:continue
        order=arms[:]
        rnd.shuffle(order)
        tasks.extend((f,a) for a in order)
    print(tag,len(tasks),'remaining',flush=True)
    def one(job):
        f,a=job
        cmd,settings=parse(a)
        env=dict(os.environ)
        if tl!='default':env['ROUTE_TL']=tl
        else:env.pop('ROUTE_TL',None)
        # A labeled arm may explicitly override the common budget for a
        # controlled sensitivity test, e.g. later:ROUTE_TL=1.8.
        env.update(settings)
        o=out/(f.stem+'.'+str(arms.index(a))+'.out')
        logpath=o.with_suffix('.log')
        start=time.monotonic()
        try:
            with open(f) as inp,open(o,'w') as r:
                p=subprocess.run([cmd],stdin=inp,stdout=r,stderr=subprocess.PIPE,text=True,env=env,timeout=5.02)
            logpath.write_text(p.stderr)
            status=p.returncode
            counts=re.search(r'stats (\d+) (\d+) (\d+)',p.stderr)
        except subprocess.TimeoutExpired:
            status=-1;counts=None
        dt=time.monotonic()-start
        s=subprocess.run([base/'scorer',f,o],capture_output=True,text=True)
        score=dict(line.split(': ',1) for line in s.stdout.splitlines())
        if s.returncode or dt>5.0:status=status or 1
        c,b=score.get('cost','0 / 1').split(' / ')
        prof=re.search(r'(?:^p|shh_)(\d+)_',f.stem)
        return [f.stem,int(prof[1]) if prof else f.stem,a,status,round(dt,5),float(score.get('points',0)) if not status else 0,float(c)/int(b),score.get('gain',0),score.get('risk',0),*(counts.groups() if counts else ['']*3)]
    chunk=math.lcm(len(arms),workers)
    # Small blocks allow a single interrupted case to be rerun by itself.
    with open(fout,openmode) as log, futures.ThreadPoolExecutor(max_workers=workers) as pool:
        writer=csv.writer(log)
        if openmode=='w':writer.writerow('name profile arm status elapsed score cost gain risk chains steps accepted'.split())
        last=None
        while tasks:
            other=competing()
            if other:
                if last is None or time.monotonic()-last>60:
                    print('Waiting for CPU access.',len(other),other[:2],flush=True)
                    last=time.monotonic()
                time.sleep(1)
                continue
            result=list(pool.map(one,tasks[:chunk]))
            other=competing()
            if other:
                print('Repeating block after interruption.',other[:2],flush=True)
                continue
            writer.writerows(sorted(result,key=lambda q:(q[0],arms.index(q[2]))))
            tasks=tasks[chunk:];log.flush()
            print(tag,len(tasks),'remaining',sum(bool(q[3]) for q in result),'errors',flush=True)
    show(tag)

def show(tag):
    rows=collections.defaultdict(dict)
    arms=[]
    for r in csv.DictReader(open(data/(tag+'.csv'))):
        a=r['arm']
        if a not in arms:arms.append(a)
        rows[r['name']][a]=r
    rows=[x for x in rows.values() if len(x)==len(arms)]
    if not rows:return
    print(tag,len(rows),'cases')
    print('arm total change 95%_profile_interval W/L/T quality cost risk errors max_seconds chains_M steps_M')
    for a in arms:
        scores=[];diff=[];cost=[];risk=[];dct=collections.defaultdict(list)
        err=0;counts=[];times=[]
        for q in rows:
            r=q[a];b=q['v38_original'];sv=float(r['score']);bv=float(b['score']);d=sv-bv
            err+=bool(int(r['status']))
            mean=d/math.log(sv/bv) if sv*bv>0 and d else 0
            scores.append(sv);diff.append(d);dct[r['profile']].append(d)
            cost.append(mean*(float(b['cost'])-float(r['cost'])))
            risk.append(.002*mean*(float(b['risk'])-float(r['risk'])))
            times.append(float(r['elapsed']))
            if r['chains'] and int(r['chains']):counts.append((int(r['chains']),int(r['steps'])))
        means=[st.mean(v) for v in dct.values()]
        g=random.Random(36)
        boot=sorted(sum(g.choices(means,k=len(means)))*25/len(means) for _ in range(5000))
        w=sum(d>1e-9 for d in diff);l=sum(d<-1e-9 for d in diff)
        dp,cp,rp=(25*st.mean(v) for v in [diff,cost,risk])
        print(a,f'{25*st.mean(scores):.4f} {dp:+.4f} [{boot[125]:+.4f},{boot[4874]:+.4f}] {w}/{l}/{len(diff)-w-l} {dp-cp-rp:+.3f} {cp:+.3f} {rp:+.3f} {err} {max(times):.3f}',*(f'{st.mean(v)/1e6:.3f}' for v in zip(*counts)))
if __name__=='__main__':
    if sys.argv[1]=='show':
        for tag in sys.argv[2:]:show(tag)
    else:
        tag,path,tl,workers,draws,*arms=sys.argv[1:]
        run(tag,path,tl,int(workers),int(draws),arms)
