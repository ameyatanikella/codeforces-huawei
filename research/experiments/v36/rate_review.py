"""Sensitivity to the slowest CPU calibration blocks with paired controls."""

from pairedc import read_panel
import sys, collections as co, statistics as st


def inspect(tag):
    plan, rows = read_panel(tag)
    cache = co.defaultdict(dict)
    units = co.defaultdict(dict)
    for r in rows:
        cache[r["file"]][r["arm"]] = float(r["points"])
        units[r["file"]][r["arm"]] = float(r["reported_cpu"])
    a = [q["name"] for q in plan["arms"]]
    p = "v27b"
    assert all(set(x) == set(a) for x in cache.values())
    blocks = plan["blocks"]
    keys = [x["cases"] for x in blocks]
    rates = [x["rate"] for x in blocks]
    omit = min(range(len(rates)), key=rates.__getitem__)
    print("clock blocks and median of within-case ranges of simulated CPU")
    for j, g in enumerate(keys):
        print(
            j,
            len(g),
            round(rates[j], 4),
            round(st.median(max(units[k].values()) - min(units[k].values()) for k in g), 5),
        )
    print("arm vs27 all / omitSlowest / omit last two / min max of each one omitted")
    for arm in a:

        def d(skip):
            return 25 * st.fmean(
                cache[k][arm] - cache[k][p] for j, q in enumerate(keys) if j not in skip for k in q
            )

        v = [d([j]) for j in range(len(keys))]
        print(
            arm,
            *[round(t, 4) for t in [d([]), d([omit]), d([len(keys) - 1, len(keys) - 2]), min(v), max(v)]],
        )


if __name__ == "__main__":
    inspect(sys.argv[1])
