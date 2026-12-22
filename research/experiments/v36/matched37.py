"""Prespecify a new compact release test against all four archived v36 submissions."""
import os,json,sys,random,subprocess,argparse
from pathlib import Path
from confirmation import (ROOT,OUT,HERE,RESEARCH,registry,sha,controls,read_panel,ids,record,
                           seed_for,write,check,verify,Toolchain)
from precision36 import estimate
from verified37 import sources

def hashes(builds):
    a={x:sha(ROOT/'versions/compact'/(x+'.cpp'))for x in controls}
    for x in builds:
        if x in ['v36c','v36d']:
            a[x]=sha(Path('release')/(x+'.cpp'))
            assert a[x]==json.loads(Path(x+'.lock.json').read_text())['sha256']
        elif x.startswith('v37'):
            a[x]=sha(Path('../v37/release')/(x+'.cpp'))
            assert a[x]==json.loads((Path('../v37')/(x+'.lock.json')).read_text())['sha256']
        else:
            a[x]=sources(x)[0]['sha256']
    assert len(set(a.values()))==len(a)
    return a

def freeze(label,trial):
    if record(label).exists():raise FileExistsError(label)
    methods=['v36c','v36d',trial]
    release=hashes(methods)
    cfg=json.loads((RESEARCH/'results/cf_local/selection.json').read_text())
    assert sha(HERE/'profiles.json')==cfg['sha']
    base='updated' if cfg['choose']=='lock'else'prior'
    prior=['audit'+base+str(i)for i in [1,2]]
    est=estimate(prior,'v36b','v36')
    rng=random.Random(seed_for(label))
    seen=set()
    for f in (OUT/'runs').glob('*/plan.json'):
        seen.update(ids(json.loads(f.read_text())))
    exclude=registry/(label+'.seen')
    write(exclude,sorted(seen))
    plans=[dict(tag=label+str(j+1),seed=rng.randrange(10**9,10**10),shuffle=rng.randrange(10**6))
         for j in range(est['batches'])]
    stress=dict(tag=label+'limit',share='0.55',shuffle=418277)
    shh=dict(tag=label+'shh',shuffle=rng.randrange(10**6))
    assert not any((OUT/'runs'/v['tag']).exists()for v in plans+[stress,shh])
    write(record(label),dict(methods=methods,digests=release,configuration=cfg['sha'],precision=est,panels=plans,
                               stress=stress,shh=shh,exclude=sha(exclude)))
    print('Frozen',label,trial,'panels',len(plans),'seen',len(seen),flush=True)

def run(spec,label,n,rescore):
    methods=spec['methods'];arm=methods[-1]
    assert spec['configuration']==sha(HERE/'profiles.json') and spec['digests']==hashes(methods)
    exclude=registry/(label+'.seen')
    assert sha(exclude)==spec['exclude']
    seen=set(json.loads(exclude.read_text()))
    def call(*args):
        print('Launching', *map(str,args),flush=True)
        subprocess.run([sys.executable,*map(str,args)],check=True)
    def panel(info,mode):
        k=min(n,2) if mode=='shh' else n
        opts={'shh':['--engine','project','--inputs','../research_v20/bench_shadow_holdout','--mode','release'],
            'stress':['--share','0.55','--inputs',OUT/'cases'/spec['panels'][0]['tag']],
            'normal':[]}[mode]
        tag=info['tag']
        if not (OUT/'runs'/tag).exists():
            call('screen37.py',tag,info.get('seed',0),info['shuffle'],arm,'--older','--workers',k,*opts)
        elif rescore:verify(Toolchain('project'if mode=='shh'else'native','20'),tag,k)
        plan=check(tag,spec['digests'],info['shuffle'],mode)
        if mode=='normal':
            assert ids(plan).isdisjoint(seen)
            seen.update(ids(plan))
            mf=json.loads((OUT/'cases'/tag/'manifest.json').read_text())
            assert mf['seed']==info['seed'] and mf['config']==json.loads((HERE/'profiles.json').read_text())
        if mode!='shh':
            assert plan['toolchain']['standard']=='20'
        return plan
    fresh=[panel(r,'normal')for r in spec['panels']]
    assert ids(fresh[0])==ids(panel(spec['stress'],'stress'))
    panel(spec['shh'],'shh')
    normal=[x['tag']for x in spec['panels']]
    refs=['v36d','v36c']+controls
    for name,tags in [('full',normal),('short',[spec['stress']['tag']]),('default',[spec['shh']['tag']])]:
        prefix='../v37/'+label+'_'+name
        call('fixedpanel.py',arm,*tags,'--refs',*refs,'--dest',prefix)
        for ref in refs:call('pairedc.py',*tags,'--control',ref,'--arms',arm,'--output',prefix+'_'+ref+'.csv')
    call('../cf_local/stability.py',*normal,'--folder','../v37','--name',label+'_stability','--arms',*methods)
    print('All runs completed',label,flush=True)

if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('label');ap.add_argument('--freeze')
    ap.add_argument('--run',action='store_true');ap.add_argument('--rescore',action='store_true')
    ap.add_argument('--workers',type=int,default=int(os.getenv('WORKERS','4')))
    args=ap.parse_args()
    if args.freeze:freeze(args.label,args.freeze)
    spec=json.loads(record(args.label).read_text())
    if args.run:run(spec,args.label,args.workers,args.rescore)
    elif not args.freeze:print(spec['panels'])
