"""Secondary check for interruptions. Keep all original runs and selections intact."""
import argparse
import csv
import collections as co
import io
import json
import math
import statistics as st
import sys
from contextlib import redirect_stdout
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]/"tools"))
from cfbench import OUT,RESEARCH
from cfbench.effects import read_panel
import catalog,fit,history_views

def omissions(plan,rows):
    # There is no calibration probe in an unscaled release run.
    blocked={}
    for j,r in enumerate(plan.get("blocks", []),1):
        ratio=r['rate']/plan['speed']['rate']
        if r['host_share']<.90 or not .8<=ratio<=1.25:
            for key in r['cases']: blocked[key]=f"probe {j}"
    for row in rows:
        if float(row['time'])>max(2.,3*float(row['cpu'])):
            blocked[row['file']]='host interruption'
    return blocked

def compact(tag,control,sub):
    plan,rows=read_panel(tag)
    flags=omissions(plan,rows)
    index=co.defaultdict(dict)
    for row in rows:
        index[row['arm']][row['file']]=row
    if control not in index:raise ValueError("Missing "+control+" on "+tag)
    base=index[control]
    assert len(base)==len(plan['sources'])
    for arm,v in index.items():
        if arm==control or sub and arm not in sub:continue
        assert v.keys()==base.keys()
        d={k:float(v[k]['points'])-float(base[k]['points']) for k in v}
        good=[k for k in d if k not in flags]
        by=co.defaultdict(list);same=co.defaultdict(list)
        for k,x in d.items():
            key=v[k]['profile'] or k
            by[key].append(x)
            if k in good:same[key].append(x)
        def grouped(r):return 25*st.fmean(st.fmean(r[k]) for k in same) if same else None
        yield dict(tag=tag,arm=arm,control=control,n=len(d),unstable=len(flags),
            bad_rows=sum(q['status']!='OK'for q in v.values()),
            all_delta=25*st.fmean(d.values()),retained_delta=25*st.fmean(d[k]for k in good)if good else None,
            shared_levels=len(same),all_common=grouped(by),retained_common=grouped(same),
            flagged=' '.join(sorted(flags)))

def training_audit():
    # Compare the selection criterion for the third stage with and without
    # entire input groups touched by a calibration or timing anomaly.
    # A sibling can be held out with its paired repeat and all controls.
    main='mix03';repeat='repeat03'
    flags=set()
    views=[]
    for tag in (main,repeat):
        plan,rows=read_panel(tag)
        flags.update(omissions(plan,rows))
        folder=Path(plan["inputs"]).name
        views.append(list(csv.DictReader((history_views.VIEWS/'runs'/tag/'scores.csv').open())))
    manifest=json.loads((OUT/'cases'/folder/'manifest.json').read_text())
    assert manifest['siblings']==4
    target={k:catalog.features(o)for k,o in catalog.official().items()}
    old=fit.targets_noise()
    result=[]
    for mode in ('complete','timing'):
        policy=flags if mode=='timing' else set()
        idx=co.defaultdict(list);specs={}
        for case in manifest['cases']:
            key=case['id']
            if key in policy:continue
            idx[key]=[q for q in views[0] if q['file']==key and q['arm'] in catalog.TRAIN]
        by=co.defaultdict(list)
        for key,rows in idx.items():
            one=catalog.training(rows,dict(manifest,siblings=1))
            for i,(spec,t) in one.items():
                specs[i]=spec
                by[i].extend(t)
        var=co.defaultdict(list)
        a,b=[{(x['file'],x['arm']):x for x in rows if x['arm']in ('v20','v26b') and x['file']not in policy and x['valid']=='1'}for rows in views]
        for key in sorted(a.keys()&b.keys()):
            x,y=a[key],b[key]
            assert x['input_sha']==y['input_sha'] and x['seed']!=y['seed']
            u,v=map(float,(x['points'],y['points']))
            if min(u,v)>0:var[int(x['profile'])].append(100*abs(math.log(u/v)))
        trials=co.defaultdict(list)
        for i,measurements in by.items():
            spec=specs[i]; k=spec['slot']
            if mode=='complete'and len(measurements)<4:continue
            if mode=='timing'and len(measurements)<2:continue
            aux=(st.mean(var[i]),old[k])if i in var else None
            trials[k].append((fit.criterion(spec,measurements,target[k],aux),i,len(measurements)))
        for k in target:
            loss,i,n=min(trials[k])
            result.append(dict(mode=mode,slot=k,profile=i,n=n,loss=loss,kind=specs[i]['family']))
    selected={int(r['slot']):int(r['profile'])for r in csv.DictReader(open('families_finalist.metrics.csv')) if r['selected']=='1'}
    first,second=[{r['slot']:r['profile'] for r in result if r['mode']==m}for m in ('complete','timing')]
    assert first==selected
    changed=[k for k in first if first[k]!=second[k]]
    print('Sensitivity only,',len(flags),'affected pairs of inputs,',len(changed),'of 25 finalist choices change',changed)
    return result

def save(path,rows):
    path.parent.mkdir(exist_ok=True,parents=True)
    with path.open('w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("tags",nargs="+")
    ap.add_argument("--base",default="v27b")
    ap.add_argument("--folder",type=Path,default=RESEARCH/'results/cf_local')
    ap.add_argument("--name",default="timing")
    ap.add_argument("--arms",nargs='+')
    ap.add_argument("--training",action='store_true')
    opt=ap.parse_args()
    data=[]
    for tag in opt.tags:
        rows=list(compact(tag,opt.base,opt.arms))
        print(tag,rows[0]['unstable'],'of',rows[0]['n'],'inputs in affected blocks')
        data.extend(rows)
    save(opt.folder/(opt.name+'.csv'),data)
    if opt.training:save(opt.folder/(opt.name+'_choices.csv'),training_audit())
