"""Before inspecting the chosen build, estimate power for a new independent mixed panel."""
from collections import defaultdict
import argparse,statistics as st,math
from pairedc import read_panel
from cfbench.effects import components
from cfbench import write_json

def estimate(tags,x,y):
    keys=set();profiles=defaultdict(list);panels=defaultdict(list)
    for t in tags:
        p,rr=read_panel(t)
        pairs=defaultdict(dict)
        for r in rr:
            if r['arm'] in (x,y):pairs[r['file']][r['arm']]=r
        for items in pairs.values():
            a,b=items[x],items[y];v=components(a,b)[0]
            assert a['input_sha']not in keys
            keys.add(a['input_sha'])
            profiles[int(a['profile'])].append(v)
            panels[t,int(a['sibling'])].append(v)
    assert len(profiles)==25 and all(len(g)==25 for g in panels.values())
    n=len(panels)
    assert n>1 and all(len(g)==n for g in profiles.values())
    sig=math.sqrt(sum(st.variance(x) for x in profiles.values()))
    totals=[sum(v)for v in panels.values()]
    # This is conditional on keeping the profile definitions constant.
    wanted=max(1,math.ceil((1.96*sig/.12)**2))
    return dict(first=x,second=y,observed=n,mean=st.fmean(totals),single_estimate=sig,
           empirical_panels=st.stdev(totals),raw_siblings=wanted,batches=min(9,max(3,(wanted+3)//4)),
           halfwidth_12=1.96*sig/math.sqrt(12),detectable_12=(1.96+.84)*sig/math.sqrt(12),
           detectable_24=(1.96+.84)*sig/math.sqrt(24),
           sensitivity_leave_one_family=[min(math.sqrt(max(0,sig*sig-st.variance(r)))for r in profiles.values()),
            max(math.sqrt(max(0,sig*sig-st.variance(r)))for r in profiles.values())])

def main(args):
    values=[estimate(args.tags,x,y)for x,y in [('v36b','v36'),('v36','v27b'),('v36b','v27b')]]
    print('arm base existing panels expected SD 25 direct SD desired rows batches halfwidth12 detectable12 detectable24')
    for item in values:
        print(item['first'],item['second'],item['observed'],*[round(item[k],4) for k in 'single_estimate empirical_panels raw_siblings batches halfwidth_12 detectable_12 detectable_24'.split()])
    if args.write:write_json(args.write,dict(batches=values[0]['batches'],source=args.tags,results=values))
if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('tags',nargs='+')
    from pathlib import Path
    ap.add_argument('--write',type=Path)
    main(ap.parse_args())
