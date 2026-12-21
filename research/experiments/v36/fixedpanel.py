"""Two distinct sources of variation in paired release comparisons.

For a fixed case mix draw new siblings within each profile. Separately compare
sensitivity to the choice of profiles. Do not combine compilers as independent
observations. All reported deltas are raw scorer changes.
"""

from collections import defaultdict
from pathlib import Path
from decimal import Decimal
import argparse, csv, json, math, random, statistics as st
from pairedc import read_panel, measure, intervals
from cfbench import OUT, RESEARCH, sha, write_json
from cfbench.effects import components

def historical():
    named = {'v27b','v36_g20','v36_g23','v36b_g20','v36b_g23','v20'}
    data=defaultdict(dict)
    with (RESEARCH/'results/official_results.csv').open()as f:
        for r in csv.DictReader(f):
            if r['version'] in named:
                d=data[r['version']];i=int(r['test']);assert i not in d
                d[i]=Decimal(r['points'])
    return {k:sum(vals.values())for k,vals in data.items() if len(vals)==25}

def quantile(v,p):
    x=(len(v)-1)*p
    i=int(x)
    return v[i]+(v[min(len(v)-1,i+1)]-v[i])*(x-i)
def summarize(sims):
    a=sorted(sims)
    return [quantile(a,t) for t in (.025,.50,.975)]
def stratified(data,seed=140251,reps=12000):
    groups=[data[k]for k in sorted(data)]
    assert len(groups)==25 and len(set(map(len,groups)))==1
    n=len(groups[0])
    if n<2:return {}
    rng=random.Random(seed);fixed=[];single=[]
    for _ in range(reps):
        chosen=[rng.choices(g,k=n) for g in groups]
        fixed.append(sum(sum(v)for v in chosen)/n)
        single.append(sum(v[0]for v in chosen))
    return dict(fixed_family_bootstrap=summarize(fixed),
         fixed_family_se=math.sqrt(sum(st.variance(g)for g in groups)/n),
         single_draw_variation=summarize(single),
         resampling_reps=reps)

def compare(tags,arm,ref,details):
    score=historical()
    curves=defaultdict(list)
    panels=defaultdict(list)
    fresh=set()
    versions=set()
    assignment=set()
    series=[]
    for tag in tags:
        plan,rows=read_panel(tag)
        versions.add(tuple(sorted((v['name'],v['source_sha'])for v in plan['arms']if v['name']in (arm,ref))))
        assignment.add((plan['mode'],plan['toolchain']['standard'],plan['toolchain']['engine'],plan['share'],plan['seed']))
        pairs=defaultdict(dict)
        for r in rows:
            if r['arm']in(arm,ref):pairs[r['file']][r['arm']]=r
        assert len(pairs)==len(plan['sources'])
        for file,pair in pairs.items():
            a,b=pair[arm],pair[ref]; key=a['input_sha']
            assert key not in fresh
            fresh.add(key)
            family=int(a['profile']);panel=tag+'/'+str(a['sibling'])
            delta=components(a,b)[0]
            curves[family].append(delta)
            panels[panel].append((family,delta))
            details.append(dict(tag=tag,file=file,arm=arm,reference=ref,panel=panel,family=family,
                    difference=delta,**dict(zip(['gain','cost','risk','failure'],components(a,b)[1:])),
                    a=a['points'],b=b['points'],status=a['status'],reference_status=b['status'],
                    hash=key))
        series.append((tag,plan,rows))
    if len(versions)!=1 or len(assignment)!=1 or len(next(iter(versions)))!=2:
        raise ValueError('Source or execution mode changed')
    for name,v in panels.items():
        assert sorted(k for k,_ in v)==list(range(1,26)),name
    whole,_=measure(series,arm,ref)
    assert not whole['status_failures'] or whole['per25']['failure']<=100
    percase=[st.fmean(curves[j]) for j in range(1,26)]
    assert abs(sum(percase)-whole['per25']['delta'])<1.e-8
    fixed=stratified(curves)
    msg=dict(reference=ref,n=len(fresh),with_profile_variation=whole['profile_bootstrap95'],
        per25=whole['per25'],WLT=whole['WLT'],failures=whole['status_failures'],
        reference_failures=whole['control_failures'],**intervals(percase),**fixed,
        profiles=percase,panels={k:sum(v for _,v in t)for k,t in sorted(panels.items())})
    if ref=='v27b':
        target=Decimal(914)-score[ref]
        msg.update(official_improvement_required=str(target),local_effect_minus_required=whole['per25']['delta']-float(target))
    print(arm,'vs',ref,whole['n'],round(sum(percase),4),'fixed families',*[round(x,4)for x in fixed.get('fixed_family_bootstrap',[])],
           'mix',*[round(x,4)for x in whole['profile_bootstrap95']],'positive panels',whole['panels_up'],'/',len(panels))
    return msg

def main(a):
    details=[]
    out={k:compare(a.tags,a.arm,k,details)for k in a.refs}
    folder=Path(a.dest)
    write_json(folder.with_suffix('.json'),dict(arm=a.arm,tags=a.tags,results=out))
    with folder.with_suffix('.csv').open('w',newline='')as f:
        w=csv.DictWriter(f,list(details[0]));w.writeheader();w.writerows(details)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('arm');p.add_argument('tags',nargs='+')
    p.add_argument('--refs',nargs='+',default=['v27b','v36','v36b','v20'])
    p.add_argument('--dest',required=True)
    main(p.parse_args())
