import csv
import math
import random
import statistics
from collections import defaultdict
from pathlib import Path

root = Path(__file__).resolve().parents[1]
panels = [
    ('Prefix bridges', '915_prefix_bridges/screen', ['bridges']),
    ('Risk continuation', '915_risk_homotopy/screen', ['riskup', 'riskdown']),
    ('Assignment screen', '915_assignment_candidates/screen', ['reduced', 'forcing']),
    ('Assignment holdout', '915_assignment_candidates/confirm', ['reduced']),
    ('Window replicas', '915_window_replica/screen', ['replica', 'mild']),
    ('Mid-walk beam', '915_midband/screen', ['early', 'late']),
]

def summary(directory, arms):
    path = root / directory / 'scores.csv'
    if not path.exists():
        return []
    groups = defaultdict(dict)
    with path.open() as stream:
        for row in csv.DictReader(stream):
            groups[row['case']][row['arm']] = row
    results = []
    for arm in arms:
        by_case = []
        by_family = defaultdict(list)
        for case in groups.values():
            if not {'memo', 'memo2', arm}.issubset(case):
                continue
            candidate = case[arm]
            delta = float(candidate['points']) - statistics.mean(
                float(case[control]['points']) for control in ('memo', 'memo2')
            )
            by_case.append((delta, candidate['valid'] == 'True'))
            profile = candidate['case'].split('_')[0]
            by_family[profile].append(delta)
        x = [entry[0] for entry in by_case]
        if len(x) < 2:
            continue
        means = [statistics.mean(values) for values in by_family.values()]
        rng = random.Random(2291)
        bootstrap = sorted(
            25 * statistics.mean(rng.choices(means, k=len(means)))
            for _ in range(5000)
        )
        results.append((arm, len(x), sum(entry[1] for entry in by_case),
                        25 * statistics.mean(x), 25 * statistics.stdev(x) / math.sqrt(len(x)),
                        bootstrap[125], bootstrap[4874],
                        sum(v > 1e-9 for v in x), sum(v < -1e-9 for v in x)))
    return results

print('| Panel | Arm | Cases | Valid | Delta per 25 | Paired SE | Profile bootstrap 95% | Wins–losses |')
print('|---|---|---:|---:|---:|---:|---:|---:|')
for name, path, arms in panels:
    for arm, n, valid, delta, se, lo, hi, wins, losses in summary(path, arms):
        print(f'| {name} | {arm} | {n} | {valid} | {delta:+.3f} | {se:.3f} | [{lo:+.3f}, {hi:+.3f}] | {wins}–{losses} |')
