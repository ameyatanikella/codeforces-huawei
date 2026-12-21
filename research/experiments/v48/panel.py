"""Run paired solvers and original controls on the same inputs. Use the root directory."""
from pathlib import Path
import os,re,sys,csv,json,time,random,hashlib,subprocess,statistics as st,collections
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,'research/tools')
from cfbench import sha,worker_count
from cfbench.runner import launch,score,verdict
b=Path('bin/v48_study')
d=Path('research/results/v48')
controls=['v38_original','v36d','repeat']
def identify(arm):
    label,_,options=arm.partition(':')
    return b/('v38_original' if label=='repeat' else label),dict(i.split('=') for i in options.split(',') if i)

def busy():
    from machine import monitor
    monitor()
    if (b/"ongoing-diagnostic").exists():return ["diagnostic"]
    # Ignore interactive processes and this harness's binaries. This test only
    # inspects CPU use and executable names, never command lines or arguments.
    ps=subprocess.check_output(['ps','-Ao','pid,ppid,pcpu,etime,comm'],text=True)
    q=[]
    for line in ps.splitlines()[1:]:
        pid,ppid,cpu,tm,exe=line.split(None,4)
        if int(pid)==os.getpid() or 'v48_study/' in exe:continue
        if float(cpu)>55 and 'WindowServer' not in exe and 'ChatGPT.app' not in exe:q.append(Path(exe).name)
    return q
def quiet():
    prev=None
    while (other:=busy()):
        if prev is None or time.monotonic()-prev>=60:
            print('Waiting on',len(other),'other busy processes',flush=True)
            prev=time.monotonic()
        time.sleep(1.5)
def run(tag,dir,seconds,nworkers,subset,*additional):
    arms=controls+list(additional)
    w=worker_count(int(nworkers));assert w<=9
    directory=Path(dir)
    assert len(set(arms))==len(arms)
    assert all(identify(a)[0].exists() for a in arms)
    def match(path):
        if subset=='all':return True
        if subset.startswith('re='):return re.search(subset[3:],path.stem) is not None
        return int(re.search('_s([0-9]+)',path.stem)[1]) in list(map(int,subset.split(',')))
    files=sorted(p for p in directory.glob('*.in') if match(p))
    assert files
    out=b/tag
    out.mkdir(exist_ok=True)
    meta=dict(input=str(directory),seconds=seconds,w=w,subset=subset,arms=arms,hashes={a:sha(identify(a)[0]) for a in arms},scorer=sha(b/'scorer'),inputs={p.stem:sha(p) for p in files})
    metaFile=out/'manifest.json'
    if metaFile.exists():assert json.loads(metaFile.read_text())==meta
    else:metaFile.write_text(json.dumps(meta,indent=1))
    log=d/(tag+'.csv')
    done=set()
    if log.exists():
        done={(r['name'],r['arm']) for r in csv.DictReader(log.open())}
    env={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_')}
    if seconds!='default':env.update(ROUTE_TL=seconds)
    rng=random.Random(444989)
    rng.shuffle(files)
    pairs=[]
    for f in files:
        order=list(arms);rng.shuffle(order)
        pairs.extend((f,a)for a in order if(f.stem,a)not in done)
    print(tag,len(pairs),'remaining',flush=True)
    if not pairs:return
    quiet()
    for binary in sorted({identify(a)[0]for a in arms}):
        ex=Path('research/tests/ex/ex1.in')
        p=subprocess.run([binary],input=ex.read_bytes(),capture_output=True,check=True,env=env)
        (out/'warm.out').write_bytes(p.stdout)
        subprocess.run([b/'scorer',ex,out/'warm.out'],check=True,capture_output=True,env=env)
    def one(task):
        f,a=task
        binary,e=identify(a)
        sub=out/(f.stem+'.'+str(arms.index(a)))
        dest=Path(str(sub)+'.out');err=Path(str(sub)+'.log')
        if a.startswith('archive'):e['SAVE44']=str(sub)+'.seq'
        wall,cpu,rss,code,killed=launch(binary,env|e,f,dest,err,5.025)
        raw,lines=score(b/'scorer',f,dest)
        status=verdict(code,killed,wall,cpu,rss,cpu,'screen',raw['valid']=='yes')
        val=float(raw['points']) if status=='OK' else 0.
        cost,bud=raw.get('cost','0 / 1').split(' / ')
        r=re.match(r'(?:p|shh_)(\d+)_|slope_(\d+)\d\d_',f.stem)
        profile=int(r[1] or r[2]) if r else f.stem
        stats=re.search('stats (\\d+) (\\d+) (\\d+)',err.read_text())
        return [f.stem,profile,a,status,round(wall,6),round(cpu,6),rss,val,int(cost)/int(bud),raw.get('gain',0),raw.get('risk',0),*(stats.groups() if stats else ['']*3),sha(dest)]
    cols='name profile arm status elapsed cpu rss score cost gain risk chains steps accepted digest'.split()
    start=time.monotonic()
    with ThreadPoolExecutor(w) as pool, log.open('a')as fp:
        wr=csv.writer(fp)
        if not done:wr.writerow(cols)
        size=w
        for i in range(0,len(pairs),size):
            quiet()
            block=list(pool.map(one,pairs[i:i+size]))
            while busy() and all(t[3]=='OK' for t in block):
                # Keep every failure and repeat only blocks with external interference.
                print('Discarded successful block due to CPU load, will rerun',flush=True)
                with (out/'noisy.csv').open('a') as noise:csv.writer(noise).writerows(block)
                quiet()
                block=list(pool.map(one,pairs[i:i+size]))
            wr.writerows(block);fp.flush()
            if not ((i//size)%3==2 or len(pairs)-i<=size):continue
            print(tag,max(0,len(pairs)-i-size),'left',sum(row[3]!='OK' for row in block),'failed',round(time.monotonic()-start,1),'s','CPU/wall',round(st.mean(z[5]/z[4] for z in block if z[4]>0),3),flush=True)
    show(tag)
def show(tag):
    data=collections.defaultdict(dict)
    for r in csv.DictReader((d/(tag+'.csv')).open()):
        data[r['name']][r['arm']]=r
    arms=sorted(set(k for v in data.values() for k in v))
    complete=[v for v in data.values() if len(v)==len(arms)]
    if not complete:return
    print(tag,len(complete),'cases, arm score delta_v38 delta_v36d quality cost risk W/L/T fails max_s MiB')
    for a in controls+[k for k in arms if k not in controls]:
        dif=[];cost=[];risk=[];scores=[];d36=[];t=[];rss=[];errors=0
        for v in complete:
            r=v[a];sv=float(r['score']);scores.append(sv);d36.append(sv-float(v['v36d']['score']));ds=dc=dr=0
            for z in ['v38_original','repeat']:
                c=v[z];bv=float(c['score']);q=sv-bv
                mean=q/__import__('math').log(sv/bv) if sv*bv and q else sv
                ds+=q*.5;dc+=mean*(float(c['cost'])-float(r['cost']))*.5;dr+=mean*.001*(float(c['risk'])-float(r['risk']))
            cost.append(dc);risk.append(dr);dif.append(ds)
            t.append(float(r['elapsed']));rss.append(int(r['rss'])/1048576);errors+=r['status']!='OK'
        q,v,u,cc,rr=[25*st.mean(x)for x in (scores,dif,d36,cost,risk)]
        w=sum(d>1e-8 for d in dif);l=sum(d< -1e-8 for d in dif)
        print(a,f'{q:.4f} {v:+.4f} {u:+.4f} {v-cc-rr:+.3f} {cc:+.3f} {rr:+.3f} {w}/{l}/{len(dif)-w-l} {errors} {max(t):.4f} {max(rss):.1f}')
if __name__=='__main__':
    if sys.argv[1]=='show':
        for t in sys.argv[2:]:show(t)
    else:run(*sys.argv[1:])
