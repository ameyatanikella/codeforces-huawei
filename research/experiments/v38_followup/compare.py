"""Compare the follow-up builds to both previously submitted binaries."""
from pathlib import Path
from collections import defaultdict
import csv,random,statistics as st,math,sys

results=Path('research/results/v38_reconnect')
for tag in sys.argv[1:]:
    rows=defaultdict(dict)
    for r in csv.DictReader((results/(tag+'.csv')).open()):
        assert r['arm'] not in rows[r['name']]
        rows[r['name']][r['arm']]=r
    arms=list(next(iter(rows.values())))
    assert all(set(r)==set(arms) for r in rows.values())
    print(tag,len(rows),'cases')
    print('| arm | control | score/25 | change | 95% profile interval | W/L/T | 497 | other | max s | errors |')
    for baseline in ['v36d','later','v38']:
        if baseline not in arms: continue
        for arm in arms:
            if arms.index(arm)<arms.index(baseline) or (arm==baseline and arm!='v36d'): continue
            groups=defaultdict(list)
            v=[];tot=[];wall=[];parts=[[],[]];err=0
            for name,row in rows.items():
                a,b=row[arm],row[baseline]
                x=float(a['score'])
                change=x-float(b['score'])
                v.append(change);tot.append(x);wall.append(float(a['elapsed']))
                groups[a['profile']].append(change)
                parts[int('_N497' not in name)].append(change)
                err+=int(a['status'])!=0
            assert len(groups)==25 and len(set(map(len,groups.values())))==1
            means=list(map(st.mean,groups.values()))
            g=random.Random(389019)
            boot=sorted(sum(g.choices(means,k=25)) for _ in range(10000))
            w=sum(t>1e-9 for t in v);l=sum(t<-1e-9 for t in v);u=len(v)-w-l
            large,small=[25*sum(p)/len(v) for p in parts]
            print(f'| {arm} | {baseline} | {25*st.mean(tot):.4f} | {sum(means):+.4f} | {boot[250]:+.4f} to {boot[9749]:+.4f} | {w}/{l}/{u} | {large:+.4f} | {small:+.4f} | {max(wall):.3f} | {err} |')
    if 'o38obs' in arms:
        for arm in arms:
            def count(w,f):return sum(int(r[w][f] or 0) for r in rows.values())
            if count(arm,'steps'):
                ratios=[100*(count(arm,f)/count('o38obs',f)-1) for f in ['steps','chains','accepted']]
                print(arm,'change % iterations / chains / accepts',*(f'{x:+.2f}' for x in ratios))
