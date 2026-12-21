"""Evaluate frozen simulated models against held-out releases, never during fitting."""

import collections as co
import csv
import math
import random
import statistics as st
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import OUT, RESEARCH

VERS = ("v20", "v27b", "v36", "v36b")
PAIRS = (("v27b", "v20"), ("v36", "v27b"), ("v36b", "v27b"), ("v36b", "v36"))
IDX = range(1, 26)


def get_official():
    official = co.defaultdict(dict)
    for r in csv.DictReader((RESEARCH / "results/official_results.csv").open()):
        v, k = r["version"], int(r["test"])
        if v not in ("v20", "v27b", "v36_g20", "v36_g23", "v36b_g20", "v36b_g23"):
            continue
        assert k not in official[v]
        official[v][k] = dict(
            points=float(r["points"]), cpu=int(r["time_ms"]) * 0.001, rss=int(r["mem_mb"])
        )
    assert len(official) == 6 and all(len(v) == 25 for v in official.values())
    return official


def target(off, compiler, arm, i, metric):
    versions = (
        (arm,)
        if arm in off
        else (arm + "_g20", arm + "_g23")
        if compiler == "mean"
        else (arm + "_g" + compiler,)
    )
    return st.mean(off[a][i][metric] for a in versions)


def groups(tags):
    data = co.defaultdict(dict)
    seeds = set()
    miss = 0
    for tg in tags:
        base = OUT / "runs" / tg
        with (base / "scores.csv").open() as f:
            for r in csv.DictReader(f):
                v = r["arm"]
                if v not in VERS:
                    continue
                idx = (tg, int(r["sibling"]), int(r["profile"]))
                assert v not in data[idx]
                data[idx][v] = r
                miss += int(r["status"] != "OK")
    assert all(len(r) == len(VERS) for r in data.values())
    for idx, r in data.items():
        assert idx[2] in IDX
        assert len({x["input_sha"] for x in r.values()}) == 1
        assert len({x["share"] for x in r.values()}) == 1
        assert r["v20"]["input_sha"] not in seeds
        seeds.add(r["v20"]["input_sha"])
    panels = {j[:2] for j in data}
    assert len(data) == 25 * len(panels)
    return data, miss


def profile(data, arm, measure):
    return [st.mean(float(r[arm][measure]) for k, r in data.items() if k[2] == j) for j in IDX]


def diff(a, b):
    return [x - y for x, y in zip(a, b)]


def ma(v):
    return st.mean(map(abs, v))


def err(a, b):
    d = diff(a, b)
    corr = st.correlation(a, b) if st.pstdev(a) > 1e-12 and st.pstdev(b) > 1e-12 else 0
    return dict(
        local=sum(a),
        official=sum(b),
        bias=sum(d),
        mae=ma(d),
        rmse=math.sqrt(st.mean(x * x for x in d)),
        median_ae=st.median(map(abs, d)),
        corr=corr,
        concordant=sum(u * v > 1e-10 for u, v in zip(a, b)),
        nonzero=sum(abs(v) > 1e-8 for v in b),
    )


def intervals(z, B=10000):
    rng = random.Random(11623269)
    sample = sorted(st.fmean(rng.choices(z, k=len(z))) for _ in range(B))
    return sample[int(0.025 * B)], sample[int(0.975 * B)]


def analyze(routes, out):
    off = get_official()
    all_stats = []
    individual = []
    full = {}
    box = []
    for label, tags in routes.items():
        data, num = groups(tags)
        print(label, len(data), "cases", num, "failed attempts")
        means = {a: profile(data, a, "points") for a in VERS}
        times = {a: profile(data, a, "reported_cpu") for a in VERS}
        full[label] = means
        for compiler in ["mean", "20", "23"]:
            reference = {a: [target(off, compiler, a, i, "points") for i in IDX] for a in VERS}
            actual = {a: [target(off, compiler, a, i, "cpu") for i in IDX] for a in VERS}
            common = dict(model=label, judge=compiler)
            for a in VERS:
                all_stats.append(
                    {**common, "measure": "level", "comparison": a, **err(means[a], reference[a])}
                )
                all_stats.append(
                    {**common, "measure": "cpu", "comparison": a, **err(times[a], actual[a])}
                )
                individual.extend(
                    dict(
                        **common,
                        profile=i,
                        arm=a,
                        local=means[a][i - 1],
                        official=reference[a][i - 1],
                        error=means[a][i - 1] - reference[a][i - 1],
                        cpu=times[a][i - 1],
                        targetcpu=actual[a][i - 1],
                    )
                    for i in IDX
                )
            for a, b in PAIRS:
                one = diff(means[a], means[b])
                real = diff(reference[a], reference[b])
                for method, d in [("delta", one), ("no_change", [0.0] * 25)]:
                    all_stats.append(
                        {**common, "measure": method, "comparison": a + "-" + b, **err(d, real)}
                    )
                if compiler == "mean":
                    q = err(one, real)
                    low, high = intervals([25 * x for x in one])
                    panel = co.defaultdict(float)
                    for k, r in data.items():
                        panel[k[:2]] += float(r[a]["points"]) - float(r[b]["points"])
                    box.append(
                        dict(
                            model=label,
                            comparison=a + "-" + b,
                            estimate=sum(one),
                            interval_lo=low,
                            interval_hi=high,
                            positive_panels=sum(e > 0 for e in panel.values()),
                            count=len(panel),
                            reported=sum(real),
                            mae=q["mae"],
                            zero_mae=ma(real),
                        )
                    )
        for v in VERS:
            rr = next(
                y
                for y in all_stats
                if y["measure"] == "level"
                and y["model"] == label
                and y["judge"] == "mean"
                and y["comparison"] == v
            )
            print(v, *[round(rr[k], 5) for k in ("local", "official", "mae", "rmse")])
    better = []
    for label, pred in full.items():
        if label == "legacy":
            continue
        for base in ("legacy", "oldlaw"):
            if base == label or base not in full:
                continue
            for a, b in [(v, None) for v in VERS] + list(PAIRS):

                def val(m):
                    return diff(m[a], m[b]) if b else m[a]

                true = val({a: [target(off, "mean", a, k, "points") for k in IDX] for a in VERS})
                x = diff(val(pred), true)
                y = diff(val(full[base]), true)
                gain = diff(list(map(abs, y)), list(map(abs, x)))
                low, h = intervals(gain)
                better.append(
                    dict(
                        model=label,
                        control=base,
                        comparison=a + "-" + b if b else a,
                        control_mae=ma(y),
                        new_mae=ma(x),
                        mae_improvement=st.mean(gain),
                        interval_lo=low,
                        interval_hi=h,
                        improved=sum(g > 0 for g in gain),
                        worsened=sum(g < 0 for g in gain),
                    )
                )
    for name, items in [("summary", all_stats), ("cases", individual), ("effects", box), ("mae", better)]:
        if not items:
            continue
        with (out.parent / (out.name + "_" + name + ".csv")).open("w") as f:
            w = csv.DictWriter(f, fieldnames=list(items[0]))
            w.writeheader()
            w.writerows(items)
    return all_stats, box, better


if __name__ == "__main__":
    dest = Path(sys.argv[1])
    dest.parent.mkdir(parents=True, exist_ok=True)
    analyze({a: v.split(",") for a, v in (arg.split("=", 1) for arg in sys.argv[2:])}, dest)
