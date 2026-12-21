from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
import os
import sys
import subprocess
import csv
import statistics as st
from locate import D


def observe(pair):
    f, seed = pair
    stem = f.name.split("_thermalpath")[0]
    folder = stem.split("_")[0]
    other = f.with_name(f.stem + ":ROUTE_RNG=93871.bin")
    if seed:
        f, other = other, f
    files = [f.with_suffix(".err"), f, f.with_suffix(".out"), other.with_suffix(".out")]
    with (D / folder / (stem + ".in")).open("rb") as stream:
        p = subprocess.run(
            [D / "movement_audit", *files], stdin=stream, capture_output=True, text=True, timeout=20
        )
    if p.returncode:
        raise ValueError((f, p.returncode, p.stderr[-250:]))
    lines = p.stdout.strip().splitlines()
    assert len(lines) == 12
    return [stem + "," + str(seed) + "," + line for line in lines]


def collect():
    inputs = [
        (f, s)
        for f in sorted((D / "drift1").glob("*_thermalpath.bin"))
        if int(f.name.split("_N")[1].split("_")[0]) >= 200
        for s in (0, 1)
    ]
    with ThreadPoolExecutor(min(int(os.environ.get("WORKERS", 4)), 4)) as ex:
        with open("cfstat/motion_by_epoch.csv", "w") as out:
            print(
                "name,seed,epoch,n,width,old,single,gap,pairs,all,rotations,consecutive,accept,real,gain,cost,risk,relief,end,changed,same,other",
                file=out,
            )
            for lines in ex.map(observe, inputs):
                for line in lines:
                    print(line, file=out)


def read():
    q = defaultdict(list)
    for r in csv.DictReader(open("cfstat/motion_by_epoch.csv")):
        q[r["epoch"], r["width"]].append({k: float(v) for k, v in r.items() if k != "name"})
    print(
        "epoch width n single separated pairs full adj2 adj3 accept actual gain cost risk relief Δedges same other"
    )
    for key, a in q.items():

        def avg(x):
            return st.mean(r[x] for r in a)

        print(
            *key,
            len(a),
            *[
                round(x, 4)
                for x in [
                    *[avg(k) for k in ("single", "gap", "pairs", "all")],
                    *[st.mean(r["consecutive"] >= j for r in a) for j in (2, 3)],
                    *[
                        avg(k)
                        for k in (
                            "accept",
                            "real",
                            "gain",
                            "cost",
                            "risk",
                            "relief",
                            "changed",
                            "same",
                            "other",
                        )
                    ],
                ]
            ],
        )


if __name__ == "__main__":
    if "--read" not in sys.argv:
        collect()
    read()
