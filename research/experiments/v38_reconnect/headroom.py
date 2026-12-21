"""Measure what selecting among existing answers could achieve in hindsight."""
import csv
from collections import defaultdict
from pathlib import Path
from statistics import mean
import sys

root = Path('research/results')
by_test = defaultdict(list)
versions = set()
with (root/'official_results.csv').open() as stream:
    for row in csv.DictReader(stream):
        versions.add(row['version'])
        by_test[int(row['test'])].append(float(row['points']))
assert len(by_test) == 25
record = sum(map(max, by_test.values()))
print(f'Official records across {len(versions)} runs | {record:.6f} | gap {915-record:.6f}')
for tag in sys.argv[1:]:
    groups = defaultdict(dict)
    with (root/'v38_reconnect'/(tag+'.csv')).open() as stream:
        for row in csv.DictReader(stream):
            a = row['arm']
            if a in ('v36d', 'v38', 'draft'):
                g = groups[row['name']]
                assert a not in g
                g[a] = float(row['score'])
    assert all(len(g) == 3 for g in groups.values())
    gain = 25 * mean(max(g.values()) - g['v36d'] for g in groups.values())
    print(f'{tag} | {len(groups)} cases | best of three vs v36d {gain:+.4f} per 25')
