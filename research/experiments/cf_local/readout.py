"""Combine repeated family-level simulation statistics, retaining every zero."""

import collections
import csv
import statistics as st
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import RESEARCH
from cfbench.effects import measure, read_panel

from assessment import PAIRS, VERS, get_official, intervals, target


def readout(runs, j):
    base = RESEARCH / "results/cf_local"
    base.mkdir(parents=True, exist_ok=True)
    raw = []
    tests = []
    reference = get_official()
    for label, tags in runs.items():
        panels = [(tag, *read_panel(tag)) for tag in tags]
        for arm in VERS:
            r = [v for _, _, items in panels for v in items if v["arm"] == arm]
            if not r:
                continue
            n = len(r)

            def samples(field):
                return [float(x[field]) for x in r]

            profile_count = collections.Counter(int(x["profile"]) for x in r)
            if len(profile_count) != 25 or len(set(profile_count.values())) != 1:
                raise ValueError(label)
            stats = dict(
                model=label,
                arm=arm,
                n=n,
                total=sum(samples("points")) * 25 / n,
                failures=sum(x["status"] != "OK" for x in r),
                actual_cpu=st.mean(samples("cpu")),
                peak_wall=max(samples("time")),
                peak_rss=max(samples("rss")),
            )
            for metric, local in [("cpu", "reported_cpu"), ("rss", "rss")]:
                t = [target(reference, j, arm, k, metric) for k in range(1, 26)]
                x = samples(local)
                stats.update(
                    {
                        metric + "_official": st.mean(t),
                        metric + "_predicted": st.mean(x),
                        metric + "_sd_judge": st.pstdev(t),
                        metric + "_sd_model": st.pstdev(x),
                        metric + "_mean_bias": st.mean(x) - st.mean(t),
                    }
                )
            raw.append(stats)
        for a, b in PAIRS:
            report, records = measure(panels, a, b)
            v = report["per25"]
            actual = [
                target(reference, j, a, k, "points") - target(reference, j, b, k, "points")
                for k in range(1, 26)
            ]
            local = [report["profile_deltas"][str(k)] for k in range(1, 26)]
            d = [abs(y) - abs(x - y) for x, y in zip(local, actual)]
            lo, hi = intervals(d)
            tests.append(
                dict(
                    model=label,
                    pair=a + "-" + b,
                    **v,
                    actual=sum(actual),
                    panel_min=min(report["panel_deltas"]),
                    panel_max=max(report["panel_deltas"]),
                    pos=report["panels_up"],
                    panels=len(report["panel_deltas"]),
                    se=report["cluster_se"],
                    mae_advantage=st.mean(d),
                    mae_lo=lo,
                    mae_hi=hi,
                    correct=sum(x * y > 0 for x, y in zip(local, actual)),
                    improved=sum(x > 1e-8 for x in d),
                    worse=sum(x < -1e-8 for x in d),
                )
            )
    for suffix, items in [("resources", raw), ("paired", tests)]:
        with (base / ("readout_" + j + "_" + suffix + ".csv")).open("w", newline="") as fp:
            w = csv.DictWriter(fp, list(items[0]))
            w.writeheader()
            w.writerows(items)
            for item in items:
                print(
                    item["model"],
                    item.get("arm", item.get("pair")),
                    *[
                        round(item[k], 4)
                        for k in (
                            ["total", "cpu_predicted", "cpu_official", "peak_rss", "failures"]
                            if suffix == "resources"
                            else ["delta", "actual", "mae_advantage", "mae_lo", "mae_hi", "correct"]
                        )
                    ],
                )


if __name__ == "__main__":
    readout({k: v.split(",") for k, v in (x.split("=", 1) for x in sys.argv[2:])}, sys.argv[1])
