"""Freeze one compact candidate before drawing a balanced, independent confirmation set.

Run from the v36 experiment directory, with D and S as for candidatec.py.
No part of this script changes the source after examining scores.
"""
from pathlib import Path
import os,json,random,re,sys,argparse,hashlib,math,subprocess
from candidatec import make, immutable, read_panel, sha, ROOT
from cftrial import OUT,HERE,RESEARCH,Toolchain,verify
from precision36 import estimate

controls=['v20','v27b','v36','v36b']
registry=Path('cfstat/confirmations')

def record(label):
    if not re.fullmatch('[a-zA-Z][a-zA-Z0-9_]{2,18}',label):raise ValueError('Bad label')
    return registry/(label+'.json')

def seed_for(label):
    return int(hashlib.sha256(('stable-2026-routing-outer-'+label).encode()).hexdigest()[:16],16)

def ids(plan):
    return set(s['sha'] for s in plan['sources'])

def write(path,info):
    immutable(path,json.dumps(info,indent=2,sort_keys=True)+'\n')

def freeze(label,name):
    meta=record(label)
    if meta.exists():raise FileExistsError(meta)
    src=make(name,check=True)[0]
    selected=json.loads((RESEARCH/'results/cf_local/selection.json').read_text())
    assert sha(HERE/'profiles.json')==selected['sha']
    audit='updated'if selected['choose']=='lock'else 'prior'
    base=['audit'+audit+str(k) for k in (1,2)]
    results=[estimate(base,a,b)for a,b in [('v36b','v36'),('v36','v27b'),('v36b','v27b')]]
    batches=results[0]['batches']
    rng=random.Random(seed_for(label))
    tests=[dict(tag=label+str(k+1),seed=rng.randrange(10**9,10**10),shuffle=rng.randrange(10**6))
           for k in range(batches)]
    old=set()
    for f in sorted((OUT/'runs').glob('*/plan.json')):
        old.update(ids(json.loads(f.read_text())))
    refs={k:sha(ROOT/'versions/compact'/(k+'.cpp'))for k in controls}
    refs[name]=src['sha256']
    known=registry/(label+'.seen')
    write(known,sorted(old))
    entry=dict(candidate=src,digests=refs,prior_data=base,precision=results,panels=tests,
       stress=dict(tag=label+'limit',share='0.55',shuffle=418276),
       shh=dict(tag=label+'shh',shuffle=rng.randrange(10**6)),
       exclude=sha(known),configuration=selected['sha'])
    for t in tests+[entry['stress'],entry['shh']]:
        if (OUT/'runs'/t['tag']).exists():raise FileExistsError(t['tag'])
    write(meta,entry)
    print('Frozen',name,sha(meta),batches,'fresh groups of four panels.',len(old),'previous local inputs',flush=True)

def load(label):
    spec=json.loads(record(label).read_text())
    assert spec['configuration']==sha(HERE/'profiles.json')
    assert spec['exclude']==sha(registry/(label+'.seen'))
    assert make(spec['candidate']['name'],check=True)[0]==spec['candidate']
    return spec

def check(tag,hashes,shuffle,kind):
    p,rows=read_panel(tag)
    assert {r['name']:r['source_sha']for r in p['arms']}==hashes
    assert p['shuffle']==shuffle and p['seed']=='default'
    assert len(rows)==len(p['sources'])*len(hashes)
    assert len(ids(p))==len(p['sources'])
    if kind=='shh':
        assert p['mode']=='release'and p['share']=='actual'and p['seconds']is None
        assert len(rows)==25*len(hashes) and all(a['fits']for a in p['arms'])
    else:
        assert p['mode']=='sim' and p['share']==('0.55' if kind=='stress'else'sample')
        assert len(p['sources'])==100
    return p

def execute(spec,label,workers,rescore):
    name=spec['candidate']['name']
    seen=set(json.loads((registry/(label+'.seen')).read_text()))
    def run(*args):
        print('Running',*map(str,args),flush=True)
        subprocess.run([sys.executable,*map(str,args)],check=True)
    def timing(opts,kind):
        tag=opts['tag'];extra=[]
        k=workers
        if kind=='stress':
            extra=['--inputs',OUT/'cases'/spec['panels'][0]['tag'],'--share',opts['share']]
        elif kind=='shh':
            k=min(k,2)
            extra=['--mode','release','--engine','project','--inputs','../research_v20/bench_shadow_holdout']
        else:extra=['--deep']
        if not (OUT/'runs'/tag).exists():
            run('progression.py',tag,opts.get('seed',0),opts['shuffle'],name,'--workers',k,*extra)
        elif rescore:
            verify(Toolchain('project'if kind=='shh'else'native','20'),tag,k)
        p=check(tag,spec['digests'],opts['shuffle'],kind)
        if kind=='normal':
            assert not ids(p).intersection(seen)
            seen.update(ids(p))
        return p
    panels=[timing(t,'normal')for t in spec['panels']]
    short=timing(spec['stress'],'stress')
    assert ids(short)==ids(panels[0])
    timing(spec['shh'],'shh')
    tags=[v['tag']for v in spec['panels']]
    run('speedcase.py',tags[0],spec['stress']['tag'],name)
    run('fixedpanel.py',name,*tags,'--dest','cfstat/'+label+'_validation')
    for ref in controls:
        run('pairedc.py',*tags,'--control',ref,'--arms',name,'--output','cfstat/'+label+'_all_'+ref+'.csv')
    run('../cf_local/stability.py',*tags,'--folder','cfstat','--name',label+'_stability','--arms',name,'v36','v36b')
    print('Complete; all panels use the frozen sources.',label)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('label');p.add_argument('--freeze')
    p.add_argument('--run',action='store_true')
    p.add_argument('--rescore',action='store_true')
    p.add_argument('--workers',type=int,default=int(os.environ.get('WORKERS','4')))
    a=p.parse_args()
    if a.freeze:freeze(a.label,a.freeze)
    if a.run:execute(load(a.label),a.label,a.workers,a.rescore)
    if not a.run and not a.freeze:print(load(a.label)['panels'])
