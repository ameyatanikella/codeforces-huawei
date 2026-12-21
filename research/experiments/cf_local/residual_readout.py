"""Descriptive transfer diagnostics. Avoid recentering any generated score.

Report the level, matched delta and central failure of prediction separately.
With both compiler results present, average them on the same case first.
"""
import argparse, csv, json, math, statistics as st
from collections import defaultdict
from pathlib import Path
from assessment import IDX,err,intervals
from cfbench import OUT,RESEARCH,sha
from cfbench.effects import read_panel,measure
from cfbench.report import historical
from cfbench.build import source

FOLDER=RESEARCH/'results/cf_local'

def official(key):
    names=[key] if key in ('v27b','v20')else[key+'_g20',key+'_g23']
    runs=[historical(s)for s in names]
    return [st.fmean(float(r[i][0])for r in runs)for i in IDX]

def analyze(title,tags):
    data=[(t,*read_panel(t))for t in tags]
    first=data[0][1]
    sources={a['name']:a['source_sha'] for a in first['arms']}
    arms={k:k for k in ('v27b','v36','v36b','v36c','v36d')if k in sources}
    if 'blue2'in sources:arms['v36c']='blue2'
    if 'rotary'in sources:arms['v36d']='rotary'
    if 'v36d'in arms:
        lock=json.loads((RESEARCH/'experiments/v36/v36d.lock.json').read_text())
        assert sources[arms['v36d']]==lock['sha256']
    if 'v20cf'in sources:arms['v20']='v20cf'
    assert 'v36c'in arms and 'v27b'in arms
    frozen=json.loads((RESEARCH/'experiments/v36/v36c.lock.json').read_text())
    assert sources[arms['v36c']] in (frozen['sha256'],frozen['readable_sha256'],sha(source('v36c')))
    values=defaultdict(lambda:defaultdict(list))
    statuses=defaultdict(int);unique=set()
    sets=set()
    for tag,p,rows in data:
        assert p['mode']==first['mode']and p['share']==first['share']
        for a in p['arms']:
            if a['name']in arms.values():assert sources[a['name']]==a['source_sha']
        q=Path(p['inputs'])/'manifest.json'
        if not q.exists():q=OUT/'cases'/q.parent.name/'manifest.json'
        if q.exists():
            sets.add(json.dumps(json.loads(q.read_text())['config'],sort_keys=True))
        for j in p['sources']:
            assert j['sha']not in unique
            unique.add(j['sha'])
        for r in rows:
            statuses[r['arm']]+=int(r['status']!='OK')
            values[r['arm']][int(r['profile'])].append(float(r['points']))
    assert len(sets)<=1
    obs={a:official(a)for a in arms}
    sims={a:[st.fmean(values[k][i])for i in IDX]for a,k in arms.items()}
    assert len({len(values[k][i])for i in IDX for k in arms.values()})==1
    results=[];detail=[]
    def add(label,x,y,fail,kind):
        row=dict(group=title,n=len(unique),reported_build=label,metric=kind,errors=fail,**err(x,y))
        diffs=[abs(v)-abs(u-v)for u,v in zip(x,y)]
        if kind=='delta':
            a,b=intervals(diffs)
            row.update(zero_mae=st.mean(map(abs,y)),mae_gain=st.mean(diffs),low=a,high=b)
        else:row.update(zero_mae='',mae_gain='',low='',high='')
        results.append(row)
        for i,m,n in zip(IDX,x,y):
            detail.append(dict(group=title,reported_build=label,metric=kind,profile=i,local=m,official=n,error=m-n,abs_error=abs(m-n)))
    for k,arm in arms.items():add(k,sims[k],obs[k],statuses[arm],'score')
    for a,b in [('v27b','v20'),('v36','v27b'),('v36b','v27b'),('v36b','v36'),('v36c','v27b'),('v36c','v36'),('v36c','v36b'),('v36d','v27b'),('v36d','v36c')]:
        if b not in arms or a not in arms:continue
        dif=lambda d:[x-y for x,y in zip(d[a],d[b])]
        chk,pairs=measure(data,arms[a],arms[b])
        assert abs(sum(dif(sims))-chk['per25']['delta'])<1.e-7
        add(a+'-'+b,dif(sims),dif(obs),sum(r['status']!='OK'or r['baseline_status']!='OK'for r in pairs),'delta')
    return results,detail

def write(name,rows):
    with (FOLDER/(name+'.csv')).open('w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('sets',nargs='+')
    ap.add_argument('--name',default='physical_sensitivity')
    a=ap.parse_args()
    rows=[];points=[]
    for piece in a.sets:
        label,_,tags=piece.partition('=')
        records,profile=analyze(label,(tags or label).split(','))
        rows+=records;points+=profile
    write(a.name,rows);write(a.name+'_detail',points)
    print('set cases solver failures simulated actual bias mae rmse corr zero_gain')
    for r in rows:
        if 'v36c'in r['reported_build'] or 'v36d'in r['reported_build']:
            print(r['group'],r['n'],r['reported_build'],r['errors'],*[round(r[k],5)if r[k]!='' else '-'for k in ('local','official','bias','mae','rmse','corr','mae_gain')])
