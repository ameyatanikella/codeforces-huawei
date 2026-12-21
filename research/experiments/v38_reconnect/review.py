"""Recompute the original v38 effects by profile, regardless of seed prefix."""
from pathlib import Path
from collections import defaultdict
import json,random,re,statistics as st
for f in sorted(Path("research/experiments/v38").glob("run_*/res.json")):
    scores=defaultdict(dict)
    for name,arm,p,wall in json.loads(f.read_text()):
        scores[name][arm]=p
    if 'ctl' not in next(iter(scores.values())):continue
    for arm in sorted(next(iter(scores.values())).keys()-{'ctl'}):
        d=defaultdict(list)
        for name,v in scores.items():
            d[re.search(r'\bp(\d+)_|_p(\d+)_',name).group(0)[-4:]].append(v[arm]-v['ctl'])
        assert len(d)==25
        v=list(map(st.mean,d.values()))
        rng=random.Random(550)
        b=sorted(sum(rng.choices(v,k=len(v))) for _ in range(10000))
        print(f'| {f.parent.name} | {arm} | {len(scores)} | {sum(v):+.4f} | {b[250]:+.4f} to {b[9749]:+.4f} |')
