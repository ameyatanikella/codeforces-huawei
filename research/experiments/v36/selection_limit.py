"""How much of the gap could picking from completed whole outputs possibly address?"""

import csv
import sys
import statistics as st
import math
from pairedc import read_panel
from collections import defaultdict
from cfbench.effects import components


def evaluate(tag, hold):
    plan, records = read_panel(tag)
    baseline = next((k for k in ("blue2", "v36c") if any(a["name"] == k for a in plan["arms"])))
    arms = [a["name"] for a in plan["arms"] if a["name"] not in ("v20", "v27b", "v36", "v36b")]
    if hold:
        arms = [a for a in arms if a not in hold]
    assert baseline in arms
    cases = defaultdict(dict)
    by = defaultdict(list)
    for r in records:
        cases[r["file"]][r["arm"]] = r
        if r["arm"] == baseline:
            by[int(r["profile"])].append(r["file"])

    def score(f, a):
        return float(cases[f][a]["points"])

    assert len(by) == 25 and min(map(len, by.values())) >= 2
    rows = []
    for g, files in by.items():
        for f in files:
            order = sorted(arms, key=lambda a: -score(f, a))
            others = sorted(arms, key=lambda a: -st.fmean(score(s, a) for s in files if s != f))
            fold = sorted(
                arms,
                key=lambda a: -st.fmean(
                    score(s, a) - score(s, baseline) for k, fs in by.items() if k != g for s in fs
                ),
            )
            w = cases[f][order[0]]
            o = cases[f][baseline]
            diff, gain, cost, risk, err = components(w, o)
            row = dict(
                tag=tag,
                profile=g,
                file=f,
                n=len(arms),
                best=order[0],
                same_profile_train=others[0],
                other_profile_train=fold[0],
                best_gain=diff,
                component_G=gain,
                component_C=cost,
                component_E=risk,
                failure=err,
                ref_gain=score(f, baseline) - score(f, "v27b"),
                all_gain=score(f, order[0]) - score(f, "v27b"),
                train_gain=score(f, others[0]) - score(f, baseline),
                other_gain=score(f, fold[0]) - score(f, baseline),
            )
            for k in (1, 2, 4, 8):
                if k > len(arms):
                    continue
                row["random" + str(k)] = sum(
                    (score(f, order[i]) - score(f, baseline)) * math.comb(len(arms) - 1 - i, k - 1)
                    for i in range(len(arms) - k + 1)
                ) / math.comb(len(arms), k)
            rows.append(row)
    with open("cfstat/" + tag + "_whole.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(rows[0]))
        w.writeheader()
        w.writerows(rows)
    print(tag, len(rows), len(arms))
    for key in list(rows[0])[7:]:
        ds = [st.mean(r[key] for r in rows if r["profile"] == g) for g in by]
        print(key, round(sum(ds), 5), round(5 * st.stdev(ds), 5))


if __name__ == "__main__":
    for tag in sys.argv[1:]:
        evaluate(tag, set())
