"""Paired evaluation of compact candidates, with preexisting results kept intact."""
from pathlib import Path
import argparse, json, os
from candidatec import make, sha, read_panel
from pairedc import report
from cftrial import Toolchain, generate, OUT, HERE, load_config, verify, verify_inputs, run, RESEARCH
from cfbench.effects import detail

def study(a):
    paths=['v36','v36b']
    for name in a.names:
        paths.append(str(make(name,check=True)[2].resolve()))
    tc=Toolchain(a.engine,a.std)
    inputs=a.inputs
    if not inputs:
        if not a.suite:
            cfg=json.loads((RESEARCH/'results/cf_local/selection.json').read_text())
            assert cfg['sha']==sha(HERE/'profiles.json')
        inputs=OUT/'cases'/a.tag
        q=load_config(a.suite)
        generate(q,a.seed,a.siblings,inputs,a.workers)
        if q['engine']=='physical':verify_inputs(tc,inputs,a.workers,a.deep)
    results=run(tc,paths,inputs,a.tag,a.mode,a.workers,a.share,None,'default',a.shuffle,None)
    verify(tc,a.tag,a.workers,inputs)
    if len({r['profile'] for r in results})==25:
        for ctrl in ('v27b','v36','v36b'):
            out='cfstat/'+a.tag+'_vs_'+ctrl
            report([a.tag],ctrl,a.names,Path(out+'.csv'),65535)
        detail([a.tag],'v27b',output='cfstat/'+a.tag)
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
    p.add_argument('--deep',action='store_true')
    p.add_argument('--workers',type=int,default=int(os.environ.get('WORKERS','4')))
    study(p.parse_args())
