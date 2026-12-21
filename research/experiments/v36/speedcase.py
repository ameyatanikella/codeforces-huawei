"""A time sensitivity check using same-input increases and differences in those increases."""

import sys, csv, statistics as st
from collections import defaultdict
from pairedc import read_panel, intervals, signflips
from cfbench.effects import components


def get(t):
    p, items = read_panel(t)
    x = {(r["arm"], r["input_sha"]): r for r in items}
    assert p["mode"] == "sim" and len(x) == len(items)
    return p, x


def main(long, short, subject):
    p, x = get(long)
    q, y = get(short)
    assert x.keys() == y.keys() and q["share"] == "0.55" and p["share"] == "sample"
    assert all(p[k] == q[k] for k in ("seed", "toolchain", "scorer"))
    assert {a["name"]: a["source_sha"] for a in p["arms"]} == {
        a["name"]: a["source_sha"] for a in q["arms"]
    }
    assert all(
        q0["profile"] == y[k]["profile"] and q0["sibling"] == y[k]["sibling"] for k, q0 in x.items()
    )
    head = defaultdict(list)
    for (a, h), r in x.items():
        if a != subject:
            continue
        order = [x[a, h], y[a, h]]
        for b in ("v27b", "v36", "v36b", "v20"):
            run = [x[b, h], y[b, h]]
            d, e = [components(i, j) for i, j in zip(order, run)]
            timing = [float(i["virtual_cpu"]) for i in [*order, *run]]
            entry = {
                "arm": a,
                "ref": b,
                "profile": int(r["profile"]),
                "sibling": int(r["sibling"]),
                "file": r["file"],
                "input_sha": h,
                "normal": d[0],
                "low": e[0],
                "own_sensitivity": float(order[0]["points"]) - float(order[1]["points"]),
                "other_sensitivity": float(run[0]["points"]) - float(run[1]["points"]),
                "normal_cpu": timing[0],
                "slow_cpu": timing[1],
                "long_other": timing[2],
                "slow_other": timing[3],
                "atypical": int(any(x["status"] != "OK" for x in order + run)),
            }
            for u, v, k in zip(d, e, ("delta", "gain", "cost", "risk", "failure")):
                entry[k] = u - v
            assert abs(entry["own_sensitivity"] - entry["other_sensitivity"] - entry["delta"]) < 1e-8
            head[b].append(entry)
    out = []
    effects = []
    for ref, rows in head.items():
        by = defaultdict(list)
        for r in rows:
            by[r["profile"]].append(r["delta"])
        assert sorted(by) == list(range(1, 26)) and len({len(v) for v in by.values()}) == 1
        profile = [st.fmean(by[k]) for k in sorted(by)]
        vals = {
            k: 25 * st.fmean(v[k] for v in rows)
            for k in "normal low delta gain cost risk failure own_sensitivity other_sensitivity".split()
        }
        times = {
            k: st.fmean(v[k] for v in rows) for k in "normal_cpu slow_cpu long_other slow_other".split()
        }
        out.append(
            dict(
                control=ref,
                n=len(rows),
                **vals,
                **times,
                **intervals(profile),
                status_flags=sum(r["atypical"] for r in rows),
            )
        )
        effects.append(profile)
    for row, (p1, p2) in zip(out, signflips(effects, 6425371, 65535)):
        row.update(p=p1, adj=p2)
    for suffix, records in [("panels", out), ("inputs", [r for vs in head.values() for r in vs])]:
        with open("cfstat/" + short + "_sensitivity_" + suffix + ".csv", "w", newline="") as f:
            writer = csv.DictWriter(f, list(records[0]))
            writer.writeheader()
            writer.writerows(records)
    keys = "control n normal low delta gain cost risk failure se adj status_flags".split()
    print(*keys)
    for r in out:
        print(*[round(r[k], 5) if isinstance(r[k], float) else r[k] for k in keys])


if __name__ == "__main__":
    main(*sys.argv[1:])
