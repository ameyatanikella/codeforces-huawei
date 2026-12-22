"""How often could perfect hindsight over observed orders have spanned the requested gap?"""
import collections as co, math, statistics as st, csv, sys
from decimal import Decimal as D
from pathlib import Path
from cftrial import OUT,RESEARCH,read_panel,sha
from cfbench.effects import components
DEST=RESEARCH/'results/v37'
def split_labels(p,q):
    edges=lambda t:set(zip([-1]+t,t+[-1]))
    a=edges(p);b=edges(q);assert len(p)==len(q)==len(set(p)) and set(p)==set(q)
    broken=len(a-b)
    position={u:i for i,u in enumerate(p)}
    idx=[position[u]for u in q]
    # If a cut-head permutation is a product of disjoint transpositions, then strobe[x] is an involution.
    to={a:b for a,b in zip([-1]+q,q+[-1])}
    vs=[-1]+p;ix={a:i for i,a in enumerate(p+[-1])}
    z=[ix[to[e]]for e in vs];remain=set(range(len(vs)))
    sizes=[]
    while remain:
        n=0;v=next(iter(remain))
        while v in remain:
            remain.remove(v);n+=1;v=z[v]
        if n>1:sizes.append(n)
    assert sum(sizes)==broken
    return dict(jobs=len(p),broken=broken,longest=max(sizes,default=0),cycles=len(sizes),flipped=sum(i!=x for i,x in enumerate(idx)),max_shift=max(abs(i-x)for i,x in enumerate(idx)))
def calc(tag):
    plan,rows=read_panel(tag); assert [r['source_sha']for r in plan['arms']if r['name']=='v36d']==[sha(Path('../../../versions/compact/v36d.cpp'))]
    folder=OUT/'runs'/tag
    data=co.defaultdict(dict)
    for r in rows:
        bucket=data[r['file']]; assert r['arm']not in bucket
        bucket[r['arm']]=r
    def load(k,z):
        p=folder/(k+'_'+z['arm']+'.out'); assert sha(p)==z['sha256']
        return list(map(int,p.read_text().split()))
    for key,b in sorted(data.items()):
        v=b['v36d']; assert v['status']=='OK' and len(b)==len(plan['arms']) and len(set(t['input_sha']for t in b.values()))==1
        t=max([v,*b.values()],key=lambda r:float(r['points']))
        a,g,c,e,f=components(t,v)
        yield dict(tag=tag,instance=key,sha=v['input_sha'],profile=v['profile'],draw=v['sibling'],control=float(v['points']),best=float(t['points']),opportunity=a,quality=g,tokens=c,risk=e,arm=t['arm'],**split_labels(load(key,v),load(key,t)))
def weighted(x,k):
    u=sum(t['opportunity']for t in x);p=0
    if u==0:return 0
    for r in sorted(x,key=lambda t:t[k]):
        p+=r['opportunity']
        if p>=u*.50:return r[k]
def description(x):
    effect=sum(t['opportunity'] for t in x)
    def average(k):return st.fmean(t[k] for t in x)*25
    def share(k,l):return sum(t['opportunity']for t in x if t[k]<=l)/max(1.e-15,effect)
    return f"| {len(x)} | {average('opportunity'):+.4f} | {average('quality'):+.3f} | {average('tokens'):+.3f} | {average('risk'):+.3f} | {weighted(x,'broken')} | {weighted(x,'longest')} | {weighted(x,'max_shift')} | {share('longest',2):.1%} |"
def main():
    by=co.defaultdict(dict)
    for r in csv.DictReader(open(RESEARCH/'results/official_results.csv')):
        n=r['version'];t=int(r['test']);assert t not in by[n]
        by[n][t]=D(r['points'])
    a=by['v36d_g20'];b=by['v36d_g23'];assert len(a)==len(b)==25
    peak={k:max(v[k]for v in by.values()if k in v)for k in a}
    go=D(915)-sum(a.values());h=sum(peak.values())
    current=sum((a[k]+b[k])/2 for k in a);mean=(D(915)-current)/25
    tags=[r['tag']for r in csv.DictReader(open(DEST/'exploration.csv'))]
    data={k:list(calc(k))for k in tags}
    rows=sum(data.values(),[]);assert len(rows)==len({r['sha']for r in rows})
    with open(DEST/'headroom.csv','w',newline='')as f:
        w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    hist=f"""# What 915 requires

The stronger v36d result is {sum(a.values()):.10f}. Reaching 915 needs an extra {go:.10f}, or {go/25:.5f} per case. The two v36d reports average {current:.10f}. That raises the required average improvement to {mean:.5f} per case.

Even choosing the best historical score separately for every official input would yield {h:.10f} across the {len(by)} recorded runs in [the judge log](../official_results.csv). At least {D(915)-h:.5f} points must come from orders that score above those existing per-case records. This is a statement about the observed data only. A new solver can produce different orders.

## How different are the stronger answers?

Choose the best complete result on each local input after scoring every treatment and control, including v36d. This gives an upper limit for choosing among the measured answers on that input. It gives no upper limit on a new algorithm. Each row uses different inputs, two per family. Points and component contributions sum to a change per 25 against v36d. In the last four columns, count each pair in proportion to its score improvement. A tie contributes zero weight.

| Screen | Cases | Hindsight | Quality | Tokens | Risk | Median changed links | Median largest cycle | Median largest shift | Pairs alone |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
"""
    for k,values in [*data.items(),('All',rows)]:
        hist+='| '+k+' '+description(values)+'\n'
    hist+="""
To compare two paths, close each with a dummy job. For every old edge, map its original head to the new head at that tail. This is a permutation of the heads. The last column counts the gain share whose nontrivial cycles all have size two, the exact reach of one simultaneous set of swaps at disjoint cut positions. A sequence of operations can of course reach farther. The measurement describes differences between completed paths. It does not imply every changed link is necessary, or that the solver must replace them in one step.

See the [per-input distances](headroom.csv) and [ordinary paired screens](exploration.md). Recompute with gap915.py after progress37.py in research/experiments/v36.
"""
    (DEST/'headroom.md').write_text(hist)
    print(hist.splitlines()[2]);print(hist.splitlines()[4]);print(description(rows))
if __name__=='__main__':main()
