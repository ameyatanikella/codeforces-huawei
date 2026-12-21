"""Paired predictive validation using old solver orders as the observations."""

from matchfit import D, read_panel, OUT, sha, worker_count, LABELS, COLUMNS
from pathlib import Path
from collections import defaultdict
import os
import sys
import csv
import math
import json
import random
import subprocess
import statistics as st
from concurrent.futures import ThreadPoolExecutor


def jobs():
    tag = "mix03"
    plan, rows = read_panel(tag)
    src = OUT / "cases" / "pool3"
    profiles = json.loads((src / "manifest.json").read_text())["config"]["profiles"]
    slots = sorted({p["slot"] for p in profiles if p["n"] >= 200})
    random.Random(147730).shuffle(slots)
    learn = sorted(slots[: len(slots) // 2])
    print("training", learn, "others", sorted(set(slots) - set(learn)), flush=True)
    assert learn == [2, 4, 5, 11, 13, 18, 21, 22, 23, 25]
    parts = defaultdict(dict)
    for r in rows:
        if r["arm"] in LABELS:
            parts[r["file"]][r["arm"]] = r
    for k, g in sorted(parts.items()):
        idx = int(g["v20"]["profile"])
        info = profiles[idx - 1]
        assert info["profile"] == idx
        if info["n"] < 200:
            continue
        f = src / (k + ".in")
        assert sha(f) == g["v20"]["input_sha"]
        cmd = [D / "flowfit"]
        for a in LABELS:
            path = OUT / "runs" / tag / (k + "_" + a + ".out")
            assert g[a]["valid"] == "1" and sha(path) == g[a]["sha256"]
            cmd.append(path)
        yield k, info["n"], int(info["slot"] not in learn), info["slot"], cmd, f


def scan(job):
    file, n, test, grp, cmd, f = job
    with f.open("rb") as stream:
        r = subprocess.run(cmd, stdin=stream, capture_output=True, text=True, timeout=90)
    if r.returncode:
        raise SystemExit((file, r.returncode, r.stderr[-500:]))
    settings = {
        0: dict(w=0, fee=0, tension=0, steps=0, alpha=0, memory=0, error=0, capacity=0, seconds=0)
    }
    for line in r.stderr.splitlines():
        if not line.startswith("T "):
            continue
        step, w, fee, tension, it, lenx, error, cap, tm = map(float, line.split()[1:])
        for j, a in enumerate((0.75, 0.35)):
            settings[int(step) + j] = dict(
                w=int(w),
                fee=fee,
                tension=tension,
                steps=int(it),
                alpha=a,
                memory=int(lenx),
                error=error,
                capacity=cap,
                seconds=tm,
            )
    assert len(settings) == 53
    rows = []
    for line in r.stdout.splitlines():
        m, v, d, c, count, *data = map(float, line.split())
        assert len(data) == len(COLUMNS) and all(map(math.isfinite, data))
        assert c or count == n - 1
        rows.append(
            dict(
                file=file,
                n=n,
                test=test,
                family=grp,
                arm=LABELS[int(v)],
                rev=int(d),
                changed=int(c),
                method=int(m),
                count=int(count),
                **settings[int(m)],
                **dict(zip(COLUMNS, data)),
            )
        )
    assert len(rows) >= 4 * len(settings) and set(r["method"] for r in rows) == set(settings)
    return rows


def extract():
    pool = ThreadPoolExecutor(worker_count(int(os.environ.get("WORKERS", 4))))
    with pool, Path("cfstat/flowstudy.csv").open("w", newline="") as f:
        for n, rows in enumerate(pool.map(scan, jobs()), 1):
            if n == 1:
                w = csv.DictWriter(f, list(rows[0]))
                w.writeheader()
            w.writerows(rows)
            if n % 50 == 0:
                print(n, flush=True)
    print("complete", n)
    assert n == 336


def report():
    keys = COLUMNS[:6] + ["memory", "error", "capacity", "seconds"]
    records = defaultdict(list)
    settings = {}
    with open("cfstat/flowstudy.csv") as stream:
        for row in csv.DictReader(stream):
            m = int(row["method"])
            settings[m] = {key: float(row[key]) for key in ("w", "fee", "tension", "steps", "alpha")}
            key = tuple(int(row[k]) for k in ("test", "changed", "method", "family"))
            records[key].append([float(row[k]) for k in keys])
    data = defaultdict(dict)
    for (t, c, m, g), lst in records.items():
        data[t, c, m][g] = list(map(st.fmean, zip(*lst)))

    def loss(m):
        return st.mean(u[0] for u in data[0, 0, m].values())

    chosen = min(settings, key=loss)
    print("chosen", chosen, settings[chosen])
    table = []
    for m in sorted(settings, key=loss):
        for t in [0, 1]:
            for c in [0, 1]:
                vals = data[t, c, m]
                b = data[t, c, 0]
                assert vals.keys() == b.keys()
                d = dict(test=t, changed=c, method=m, **settings[m])
                for i, k in enumerate(keys):
                    diffs = [vals[g][i] - b[g][i] for g in b]
                    d[k] = st.mean(u[i] for u in vals.values())
                    d[k + "_delta"] = st.fmean(diffs)
                    d[k + "_se"] = st.stdev(diffs) / math.sqrt(len(b))
                if m in (0, chosen, 3, 23, 39) and t:
                    print(
                        "validation",
                        m,
                        c,
                        *[
                            round(d[k], 5)
                            for k in (
                                "logloss",
                                "logloss_delta",
                                "logloss_se",
                                "first_delta",
                                "top5_delta",
                                "top5_se",
                                "top24_delta",
                                "top24_se",
                                "reciprocal_delta",
                                "seconds",
                                "error",
                                "capacity",
                            )
                        ],
                    )
                table.append(d)
    with open("cfstat/flowread.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(table[0]))
        w.writeheader()
        w.writerows(table)


if __name__ == "__main__":
    if "--read" not in sys.argv:
        extract()
    report()
