"""Matched randomized wall-time panels. Run commands from the project root."""
import csv, os, sys, random, math, time, statistics as st, concurrent.futures, subprocess as sp
from pathlib import Path
from collections import defaultdict
D=Path('research/experiments/meridian')
B=Path('bin/meridian')
BASE=['kagu','kagu:r','v38_original','v38_original:r','v36d']
def cases(group):
    a=[]
    for q in group.split(','):
        name,i,*parts=q.split(':')
        p=next((b/name for b in [B,Path('bin/sparrow'),Path('bin/kestrel915'),Path('research/tests')] if (b/name).is_dir()))
        pat='*.in' if i=='all' else f'p*_s{int(i):02}_*.in'
        items=sorted(p.glob(pat))
        assert items,(p,pat)
        a+=items[slice(*map(int,parts[:2]))] if parts else items
    return a
def read(tag):
    res=defaultdict(dict)
    for t in csv.DictReader((D/(tag+'.csv')).open()):
        res[t['case']][t['arm']]=t
    return res
def report(tag, control='kagu',extra=False):
    res=read(tag)
    solvers=sorted({a for v in res.values() for a in v})
    count=max(map(len,res.values()),default=0)
    valid=[(c,v) for c,v in res.items() if control in v and len(v)==count]
    if len(valid)<2:return
    def mean25(v):return 25*st.mean(v)
    def se(v):return 25*st.stdev(v)/len(v)**.5
    print(f'group {tag}  {len(valid)}/{len(res)}  delta vs {control}, per 25, SE  W/L/T  cost risk quality, ms')
    for name in solvers:
        ys=[];cs=[];rs=[];tm=[];fs=defaultdict(list)
        if ':r' in name and name!=control:continue
        for case,v in valid:
            if name not in v:continue
            t=v[name]
            controls=[v[control]]+([v[control+':r']]if control+':r' in v else [])
            def ratio(x):return float(x['cost'])/float(x['budget'])
            y=float(t['points'])-st.mean(float(q['points'])for q in controls)
            ys.append(y)
            m=float(t['points'])-.5*y
            cs.append(m*(st.mean(map(ratio,controls))-ratio(t)))
            rs.append(.002*m*(st.mean(float(q['risk']) for q in controls)-float(t['risk'])))
            tm.append(float(t['sec']))
            fs[case.split('/')[0]].append(y)
        if len(ys)<2:continue
        w=sum(y>1e-7 for y in ys);l=sum(y<-1e-7 for y in ys)
        print(f'{name:19} {mean25(ys):+.3f} {se(ys):.3f} {w:3}/{l:3}/{len(ys)-w-l:3} {mean25(cs):+.3f} {mean25(rs):+.3f} {mean25(ys)-mean25(cs)-mean25(rs):+.3f} {st.mean(tm)*1000:.0f}', ' '.join(f'{k} {mean25(fs[k]):+.2f}'for k in sorted(fs)) if extra else '',flush=True)
def run(tag,group,tl,seed,*arms,trial_override=None):
    rng=random.Random(int(seed))
    options=list(arms)+BASE
    assert len(set(options))==len(options)
    files=cases(group)
    assert len(set(files))==len(files)
    rng.shuffle(files)
    root=B/tag;root.mkdir(exist_ok=False)
    def job(item):
        from gate import hold
        with hold(False):return job_inner(item)
    def job_inner(item):
        path,arm=item
        label=path.parent.name+'/'+path.stem
        exe,*tm=arm.split('@')
        dur=tm[0]if tm else tl
        exe,*mode=exe.split(':')
        clocked=os.getenv('CLOCKED')=='1'
        binary=B/(('cpu_' if clocked else '')+exe)
        if not binary.is_file() and not clocked:binary=Path('bin/sparrow')/exe
        out=root/(label.replace('/','_')+'_'+arm+'.out')
        env=dict(os.environ,ROUTE_TL=str(dur),ROUTE_RNG=str(seed),TRIAL=mode[0] if mode and mode[0]!='r' else '0')
        if trial_override:
            env['TRIAL']=str(trial_override(label,arm,env['TRIAL']))
        with path.open() as fi,out.open('w') as fo,out.with_suffix('.log').open('w') as fe:
            start=time.monotonic()
            p=sp.run([binary],stdin=fi,stdout=fo,stderr=fe,env=env,timeout=(18 if clocked else 2)*float(dur)+7)
            sec=time.monotonic()-start
        s=sp.run([B/'scorer',path,out],capture_output=True,text=True)
        if s.returncode or p.returncode:raise RuntimeError((arm,label,p.returncode,s.stdout))
        x=s.stdout.split()
        return [label,arm,str(dur),str(seed),x[-1],x[3],x[5],x[7],x[9],round(sec,5)]
    jobs=[(p,k) for p in files for k in rng.sample(options,len(options))]
    workers=min(9,int(os.getenv('WORKERS','6')))
    (root/'settings.txt').write_text('workers '+str(workers)+' cpu '+os.getenv('CLOCKED','0')+'\n'+' '.join(map(str,[tag,group,tl,seed,*options]))+'\n')
    with (D/(tag+'.csv')).open('x') as fp,concurrent.futures.ThreadPoolExecutor(workers) as pool:
        w=csv.writer(fp);w.writerow('case arm tl seed points cost budget gain risk sec'.split())
        for j,row in enumerate(pool.map(job,jobs)):
            w.writerow(row);fp.flush()
            if (j+1)%(25*len(options))==0:print('complete', (j+1)//len(options),flush=True)
    report(tag,extra=True)
if __name__=='__main__':
    if len(sys.argv)<5:report(*sys.argv[1:],extra=True)
    else: run(*sys.argv[1:])
