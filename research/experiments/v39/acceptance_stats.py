"""Compare search work on the same instances against the instrumented original."""
import sys
from collections import defaultdict
from statistics import mean
from report import read,ci
for tag in sys.argv[1:]:
    groups=defaultdict(dict)
    arms=[]
    for r in read(tag):
        a=r['arm']
        if a not in arms:arms.append(a)
        assert not int(r['status'])
        groups[r['name']][a]=r
    assert all(len(v)==len(arms) for v in groups.values())
    print(tag,len(groups),'cases. Score per 25 versus the control with counters. Work only for cases with repairs.')
    for arm in arms:
        d=defaultdict(list)
        work=[]
        for g in groups.values():
            r=g[arm];c=g['law']
            d[r['profile']].append(float(r['score'])-float(c['score']))
            if r['chains'] and int(c['chains']):
                work.append([int(r[k])/int(c[k]) for k in ('chains','steps','accepted')])
        print(arm,ci(d),'chains steps accepted',*(f'{mean(q):.3f}' for q in zip(*work)))

