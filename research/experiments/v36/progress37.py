"""Screen interventions against the actual v36d, preserving paired instances and dose contrasts."""
import collections,csv,json,statistics as st
from pathlib import Path
from cftrial import OUT,RESEARCH,read_panel,sha
from cfbench.effects import components,interval
D=RESEARCH/'results/v37'
families=[
 ('work37','Link meetings and joint costs','watchrotary watchearlier'),
 ('queues37','Queue interleaving','q0'),
 ('risk37','Predicted link breaks','ra'),
 ('shuttle37','Rotations and a long move','s0'),
 ('reflection37','Live reversal','f0'),
 ('prices37','Link prices','g0'),
 ('separator37','Crossing four runs','x0'),
 ('excursion37','Thermal excursions','h0'),
 ('patchroute37','Rotated loop insertion','p0'),
 ('creditpath37','History path scores','d0 da'),
 ('priority37','Rank and direction','l0'),
 ('ordinal37','Rank and precedence prices','o0'),
 ('atlas37','Exact assignment regrets','a0'),
 ('walklaw37','Windowed path probabilities','w0'),
 ('reroute37','Long alternating exchanges','k0')]
fixed={'v20','v27b','v36','v36b','v36c','v36d','v37','watchrotary','watchearlier','watchmatch37'}
def table(tag,title,skip):
    plan,data=read_panel(tag)
    names={a['name']:a['source_sha'] for a in plan['arms']}
    assert names['v36d']==sha(Path('release/v36d.cpp'))==sha(Path('../../../versions/compact/v36d.cpp'))
    active=sorted(set(names)-fixed-set(skip.split()))
    if tag=='work37':active.append('watchmatch37')
    samples=collections.defaultdict(dict)
    for row in data:
        s=int(row['sibling']);f=int(row['profile']);a=row['arm']
        assert a not in samples[s,f]
        samples[s,f][a]=row
    draws=sorted({a for a,b in samples})
    assert len(draws)==2 and len(samples)==50
    features={}
    for key,v in samples.items():
        assert set(v)==set(names)
        assert len({q['input_sha']for q in v.values()})==1
        for a in names:features[a,key]=components(v[a],v['v36d'])
    def avg(methods,draw=None,ref='v36d'):
        return st.fmean(sum(features[a,k][0]-features[ref,k][0]for k in samples if draw is None or k[0]==draw)for a in methods)/(2 if draw is None else 1)
    def choose(h):
        return min(active,key=lambda name:(-avg([name],h),name))
    wins=[choose(d)for d in draws];selected=choose(None)
    heldout=[avg([a],v)for a,v in zip(wins,draws[::-1])]
    v=[st.fmean(features[a,(s,j)][0]for s in draws for a in active)for j in range(1,26)]
    lo,hi=interval(v)
    assert abs(sum(v)-avg(active))<1.e-9
    x=dict(tag=tag,name=title,arms=len(active),mean=avg(active),low=lo,high=hi,
           guard=avg(active,ref='watchearlier'),best=selected,best_delta=avg([selected]),
           best1=wins[0],cross1=heldout[0],best2=wins[1],cross2=heldout[1],cross=st.fmean(heldout),
           failed=sum(r['status']!='OK'for r in data),runs=len(data),beats=sum(avg([a])>0 for a in active))
    return x

def write():
    rows=[table(*info)for info in families if (OUT/'runs'/info[0]/'checksums.json').is_file()]
    with (D/'exploration.csv').open('w',newline='')as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
    out=['# Structural tests against the v36d submission','',
    'Each experiment uses a different set of 50 inputs, two draws from each of 25 scenarios. The v36d submission is compiled with the same simulated clock and compiler as the other programs on that input. All changes are per 25. Negative values favor v36d. Every status other than OK contributes zero.','',
    '| Change | Variants ahead of v36d | Mean change | 95% interval | Best observed | Other draw | Failures |',
    '|---|---:|---:|---:|---:|---:|---:|']
    for r in rows:
        out.append('| [{name}]({tag}_primary.md) | {beats}/{arms} | {mean:+.4f} | {low:+.4f} to {high:+.4f} | {best} {best_delta:+.4f} | {cross:+.4f} | {failed}/{runs} |'.format(**r))
        print(r['tag'],r['arms'],*[round(r[v],4)for v in ('mean','guard','best_delta','cross')])
    out+=['','The mean averages the active variants on each input, then averages by scenario. The interval resamples scenarios together with all their variants and draws. The best observed result is selected on the same data used to report it. In the other-draw column we pick a single setting using the first draw, measure it on the second, then exchange their roles and average. This is an exploratory check. A release needs new cases after settings are fixed.','',
    'Diagnostic controls that disable an intervention are excluded from these averages and the count of active variants. Failures include all controls. The [raw summary](exploration.csv) includes the selected setting in each direction and mean differences to a build with counters and a smaller wall guard. [Fresh v37 confirmation](../v37_analysis.md) and [actual judge comparisons](judge_against_v36d.csv) use separate data.']
    (D/'exploration.md').write_text('\n'.join(out)+'\n')
if __name__=='__main__':write()
