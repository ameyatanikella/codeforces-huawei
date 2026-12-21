#!/usr/bin/env python3
"""Mutate the best-matching settings from earlier fp_sweep CSVs into a new --configs file.
usage: fp_evolve.py OUT.cfg GEN_TAG K CSV [CSV...]   (fingerprint target = official #10/#23)"""
import csv, random, sys, statistics as st, collections
sys.path.insert(0, __file__.rsplit('/', 1)[0]); from fp_sweep import SPACE
out, tag, K, csvs = sys.argv[1], sys.argv[2], int(sys.argv[3]), sys.argv[4:]
rows = collections.defaultdict(list)
for f in csvs:
    for x in csv.DictReader(open(f)): rows[x['knobs']].append(x)
def dist(xs):
    m = lambda k: st.mean(float(x[k]) for x in xs)
    return abs(m('g_v0_v2') - 5.6) + 1.5 * abs(m('g_v2_v3') - 7.5) + abs(m('g_v3_v5') - 1.9) + 0.3 * max(0, abs(m('v5') - 34.5) - 5)
ranked = sorted(rows, key=lambda k: dist(rows[k]))[:8]
rng = random.Random(tag)
with open(out, 'w') as f:
    for i in range(K):
        kn = dict(kv.split('=') for kv in ranked[min(int(rng.expovariate(0.4)), 7)].split())
        for _ in range(rng.choice([1, 2, 3])):
            k = rng.choice(list(SPACE) + ['slack'])
            if k == 'slack': kn[k] = str(round(min(2.5, max(1.02, float(kn[k]) * rng.choice([0.85, 0.93, 1.07, 1.2]))), 3))
            else: kn[k] = str(rng.choice(SPACE[k] + ([0.02, 0.03] if k == 'win' else [60, 100] if k == 'gexp' else [])))
        f.write(f"{tag}_{i:03d} " + ' '.join(f'{k}={v}' for k, v in kn.items()) + '\n')
    for k in ranked[:4]: f.write(f"{tag}_keep{ranked.index(k)} {k}\n")
