"""Summarize balanced panels. Repeat whole profiles, keeping all paired draws."""
import csv, statistics as stats, random, math, sys, collections
from pathlib import Path
data=Path('research/results/v38_reconnect')
def compare(tag,arm,control):
    rows=collections.defaultdict(dict)
    for r in csv.DictReader((data/(tag+'.csv')).open()):
        rows[r['name']][r['arm']]=r
    groups=collections.defaultdict(list)
    delta=[];cost=[];risk=[];gains=[];other=[];scores=[];times=[];fails=0
    for row in rows.values():
        x=row[arm];b=row[control]
        f=float(x['score']);g=float(b['score']);d=f-g
        mult=d/math.log(f/g) if f!=g and min(f,g)>0 else 0
        c=(float(b['cost'])-float(x['cost']))*mult
        r=.002*(float(b['risk'])-float(x['risk']))*mult
        failure=d if int(x['status']) or int(b['status']) else 0
        delta.append(d);cost.append(c);risk.append(r);gains.append(d-c-r-failure);other.append(failure)
        times.append(float(x['elapsed']));scores.append(f);fails+=bool(int(x['status']))
        groups[x['profile']].append(d)
    assert len(groups)==25 and len(set(map(len,groups.values())))==1
    values=list(map(stats.mean,groups.values()))
    rand=random.Random(3812)
    b=sorted(sum(rand.choices(values,k=25)) for i in range(10000))
    w=sum(t>1e-9 for t in delta);l=sum(t<-1e-9 for t in delta)
    print(f'| {tag} | {arm} | {control} | {len(rows)} | {25*stats.mean(scores):.4f} | {sum(values):+.4f} | {b[250]:+.4f} to {b[9749]:+.4f} | {w}/{l}/{len(delta)-w-l} | {fails} | {max(times):.3f} |')
    return tuple(25*stats.mean(v) for v in [gains,cost,risk,other])
if __name__=='__main__':
    for tag in sys.argv[1:]:
        arms=list(dict.fromkeys(row['arm'] for row in csv.DictReader((data/(tag+'.csv')).open())))
        for arm in arms:
            compare(tag,arm,'v36d')
        if 'draft' in arms:
            for arm in arms[2:]:compare(tag,arm,'draft')
