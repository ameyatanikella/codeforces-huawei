"""Predict directed contacts with calibration solely on solver versions up to v26b."""
from pairedc import read_panel
from cfbench import OUT,sha,worker_count
import collections as co, csv, statistics as st, os, math, random, subprocess, json
import concurrent.futures as cf
from pathlib import Path

D=Path(os.environ['D'])
CONFIG=json.loads(Path('../cf_local/families_first.json').read_text())['profiles']
LABELS=['v20','v26b','v17q']
COLUMNS='logloss first top5 top12 top24 reciprocal scale row_imbalance'.split()
p=Path('cfstat/matching.csv')

def jobs():
    clusters=sorted({x['slot']for x in CONFIG if x['n']>=200})
    random.Random(147730).shuffle(clusters)
    learn=set(clusters[:len(clusters)//2])
    print('training groups',sorted(learn),'reserved',sorted(set(clusters)-learn))
    for j,tag in enumerate(('mix01','mix02'),1):
        plan,rows=read_panel(tag)
        groups=co.defaultdict(dict)
        for r in rows:
            if r['arm']in LABELS:groups[r['file']][r['arm']]=r
        for k,g in sorted(groups.items()):
            idx=int(g['v20']['profile']);info=CONFIG[idx-1]
            assert info['profile']==idx
            n=info['n']
            if n<200:continue
            source=OUT/'cases'/('pool'+str(j))/(k+'.in')
            assert sha(source)==g['v20']['input_sha']
            cmd=[D/'fitmatch']
            for arm in LABELS:
                target=OUT/'runs'/tag/(k+'_'+arm+'.out')
                assert g[arm]['valid']=='1'and sha(target)==g[arm]['sha256']
                cmd.append(target)
            yield (tag,k,idx,n,info['slot'],int(info['slot'] not in learn),cmd,source)

def run(job):
    tag,k,idx,n,group,test,cmd,source=job
    with source.open('rb')as stream:
        r=subprocess.run(cmd,stdin=stream,capture_output=True,timeout=20)
    if r.returncode:raise RuntimeError((tag,k,r.returncode,r.stderr[-100:]))
    results=[]
    for line in r.stdout.decode().splitlines():
        step,v,direction,changed,count,*metrics=map(float,line.split())
        assert len(metrics)==len(COLUMNS) and all(math.isfinite(x)for x in metrics)
        assert changed or int(count)==n-1
        row=dict(tag=tag,file=k,profile=idx,group=group,test=test,n=n,method=int(step),
                 version=LABELS[int(v)],reverse=int(direction),changed=int(changed),
                 count=int(count),**dict(zip(COLUMNS,metrics)))
        results.append(row)
    assert len(results)>=88 and len({r['method']for r in results})==22
    return results

def extract():
    with cf.ThreadPoolExecutor(worker_count(int(os.getenv('WORKERS','4'))))as pool,p.open('w',newline='')as f:
        for i,batch in enumerate(pool.map(run,jobs())):
            if i==0:w=csv.DictWriter(f,list(batch[0]));w.writeheader()
            w.writerows(batch)
            if i%100==99:print(i+1,'input pairs processed',flush=True)

def stats():
    agg=co.defaultdict(lambda:[0.]*9)
    for r in csv.DictReader(p.open()):
        key=tuple(map(int,(r['test'],r['changed'],r['method'],r['group'])))
        v=agg[key]
        v[-1]+=1
        for j,col in enumerate(COLUMNS):v[j]+=float(r[col])
    grouped=co.defaultdict(dict)
    for (test,changed,method,group),v in agg.items():
        grouped[test,changed,method][group]=[x/v[-1]for x in v[:-1]]
    avg={k:[st.fmean(col)for col in zip(*g.values())]for k,g in grouped.items()}
    base=min(range(0,20,5),key=lambda a:avg[0,0,a][0])
    best=min(range(22),key=lambda a:avg[0,0,a][0])
    print('training log loss choice',best,'base',base)
    print('id     training loss    validation',*COLUMNS)
    for m in range(22):print(m,round(avg[0,0,m][0],6),*[round(x,5)for x in avg[1,0,m]])
    keys=list(dict.fromkeys((best,8,20,21)))
    out=[]
    for c in (0,1):
        for m in keys:
            a,b=grouped[1,c,m],grouped[1,c,base]
            effect={};print('held-out',m,'vs',base,'changed',c,'n',len(a),end=' ')
            assert a.keys()==b.keys()
            for i in (0,2,4,5):
                diff=[a[g][i]-b[g][i] for g in a]
                effect[COLUMNS[i]]=st.fmean(diff)
                effect[COLUMNS[i]+'_se']=st.stdev(diff)/math.sqrt(len(diff))
                print(round(effect[COLUMNS[i]],6),round(effect[COLUMNS[i]+'_se'],6),end=' ')
            print()
            out.append(dict(method=m,baseline=base,changed=c,**effect))
    with open('cfstat/price_effects.csv','w',newline='') as f:
        w=csv.DictWriter(f,list(out[0]));w.writeheader();w.writerows(out)
if __name__=='__main__':
    import sys
    if '--report'not in sys.argv:extract()
    stats()
