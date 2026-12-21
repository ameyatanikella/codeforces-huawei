"""Matched panels with the v36d release, v36c and immutable v37 experiments."""
from pathlib import Path
import argparse, json, os
from verified37 import sources
from candidatec import make as make36
from pairedc import report
from cftrial import Toolchain, generate, OUT, HERE, load_config, verify, verify_inputs, run, RESEARCH, sha
from cfbench.effects import detail

def study(a):
    ctrls=['v36c','v36d']
    paths=['release/'+n+'.cpp'for n in ctrls]
    if a.older:
        ctrls+=['v36','v36b']
        paths+=['v36','v36b']
    for name in a.names:
        if name in ('v37','v37a','v37b','v37c'):path=Path('../v37/release')/(name+'.cpp')
        elif '37' in name:path=sources(name)[2]
        else:path=make36(name,check=True)[2]
        paths.append(str(path.resolve()))
    tc=Toolchain(a.engine,a.std)
    inputs=a.inputs
    if not inputs:
        if not a.suite:
            cfg=json.loads((RESEARCH/'results/cf_local/selection.json').read_text())
            assert cfg['sha']==sha(HERE/'profiles.json')
        inputs=OUT/'cases'/a.tag
        q=load_config(a.suite)
        generate(q,a.seed,a.siblings,inputs,a.workers)
        if q['engine']=='physical':verify_inputs(tc,inputs,a.workers,True)
    results=run(tc,paths,inputs,a.tag,a.mode,a.workers,a.share,None,'default',a.shuffle,None,baseline='v36d')
    verify(tc,a.tag,a.workers,inputs)
    if len({r['profile'] for r in results})==25:
        for ctrl in ['v36d','v36c','v27b']+ctrls[2:]:
            out='../v37/'+a.tag+'_vs_'+ctrl
            report([a.tag],ctrl,a.names,Path(out+'.csv'),65535)
        detail([a.tag],'v36d',output='../v37/'+a.tag+'_primary')
    if any(r['status']!='OK' for r in results):
        print('Review all non-OK outcomes. They count as zero.')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('tag')
    p.add_argument('seed',type=int)
    p.add_argument('shuffle',type=int)
    p.add_argument('names',nargs='+')
    p.add_argument('--std',default='20')
    p.add_argument('--engine',default='native')
    p.add_argument('--mode',default='sim',choices=['sim','release'])
    p.add_argument('--suite')
    p.add_argument('--inputs',type=Path)
    p.add_argument('--siblings',type=int,default=4)
    p.add_argument('--share',default='sample')
    p.add_argument('--older',action='store_true')
    p.add_argument('--workers',type=int,default=int(os.environ.get('WORKERS','4')))
    from guard37 import reserve
    args=p.parse_args()
    with reserve():
        import subprocess
        workers=subprocess.check_output(['bash','-ec','source low_power_check.sh >&2; echo "$WORKERS"'],
            text=True,env=dict(os.environ,WORKERS=str(args.workers)))
        args.workers=min(args.workers,int(workers))
        study(args)
