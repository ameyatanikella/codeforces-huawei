"""All rankings are paired with the actual submitted v36d on identical inputs."""
from pathlib import Path
import argparse,csv,json
from cftrial import read_panel,sha
from pairedc import report
from cfbench import RESEARCH,ROOT
from cfbench.effects import measure

def evaluate(tags,arms=None,label=None):
    data=[(t,*read_panel(t))for t in tags]
    digest=sha(ROOT/'versions/compact/v36d.cpp')
    assert digest==sha(Path('release/v36d.cpp'))=='34be5b0d98f0be161b0d23dfd6b985b94bd02af52e39f978e5930240fbd3a372'
    for t,p,rows in data:
        identities={x['name']:x['source_sha'] for x in p['arms']}
        if identities.get('v36d')!=digest:raise ValueError('Exact v36d missing on '+t)
        assert len(rows)==len(identities)*len(p['sources'])
    if not arms:arms=sorted(set(identities)-{'v20','v27b','v36','v36b','v36c','v36d','v37','watchearlier','watchrotary','watchmatch37'})
    label=label or '_'.join(tags)
    folder=RESEARCH/'results/v37'
    folder.mkdir(exist_ok=True)
    prefix=folder/(label+'_primary')
    main=report(tags,'v36d',arms,prefix.with_suffix('.csv'),65535)
    guide=['# '+label+' compared with v36d','',
        'All results are matched to the unchanged v36d release on the same input. Deltas are per 25. Higher is better. The interval resamples 25 families. Adjusted p values account for the screened variants using shared sign flips. All failures count as zero.','',
        '| Candidate | Trials | Change | 95% interval | W/L/T | Panels ahead | Quality | Token cost | Risk | Failures | Adjusted p |',
        '|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|']
    for x in main:guide.append('| {arm} | {n} | {delta:+.4f} | {lo:+.4f} to {hi:+.4f} | {wlt} | {panels_up}/{panels} | {gain:+.4f} | {cost:+.4f} | {risk:+.4f} | {fails} | {adjusted_p:.4f} |'.format(**x))
    controls=[]
    for v in ['v37','watchrotary','watchearlier','watchmatch37','v36c','v27b','v20']:
        if not all(any(b['name']==v for b in p['arms'])for t,p,r in data):continue
        s,_=measure(data,v,'v36d')
        controls.append((v,s['per25']['delta'],s['profile_bootstrap95']))
    guide+=['','## Other runs against v36d','','| Run | Difference | 95% interval |','|---|---:|---:|']
    for v,d,(a,b)in controls:guide.append(f'| {v} | {d:+.4f} | {a:+.4f} to {b:+.4f} |')
    guide+=['','watchrotary is v36d with counters. watchearlier adds the revised wall guard. watchmatch37 is v37 with counters. These help explain timing noise. Only an independent comparison of the compact version can establish a release gain.']
    prefix.with_suffix('.md').write_text('\n'.join(guide)+'\n')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('tags',nargs='+');p.add_argument('--arms',nargs='+');p.add_argument('--label')
    args=p.parse_args()
    evaluate(args.tags,args.arms,args.label)
