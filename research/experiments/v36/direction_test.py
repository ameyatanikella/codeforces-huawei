"""Check the final fixed side rule on held-out groups and two seeds."""

from locate import D, records
from collections import defaultdict
import csv, math, statistics as st


def summary(table):
    return {
        key: st.fmean(r[key] for r in table) for key in ("old", "static", "movement", "correct", "simple")
    }


def run():
    out = []
    rows = []
    for p in sorted((D / "drift1").glob("*_thermalpath.bin")):
        g = int(p.name.split("_")[1])
        sel = list(records(p, g % 2, True))
        if not sel:
            continue
        rows.extend(sel)
        for part in [0, 1]:
            clip = [r for r in sel if r["past"] == part]
            if clip:
                out.append(dict(group=g, code=sel[0]["code"], past=part, n=len(clip), **summary(clip)))
    with open("cfstat/direction_check.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(out[0]))
        w.writeheader()
        w.writerows(out)
    print("n raw proxy static motion full sampled")
    for k, t in (
        [("all", rows)]
        + [(name, [r for r in rows if r["past"] == i]) for i, name in enumerate(("unseen", "seen"))]
        + [(time, [r for r in rows if r["time"] == time]) for time in (0.21, 0.44, 0.63, 0.83)]
    ):
        print(k, len(t), *[round(v, 5) for v in summary(t).values()])
    g = defaultdict(list)
    for r in rows:
        g[r["group"]].append(r["correct"] - r["old"])
    x = [st.fmean(v) for v in g.values()]
    print(
        "groups",
        len(x),
        "net difference equal profiles",
        st.fmean(x),
        "SE",
        st.stdev(x) / math.sqrt(len(x)),
        "min",
        min(x),
    )


if __name__ == "__main__":
    run()
