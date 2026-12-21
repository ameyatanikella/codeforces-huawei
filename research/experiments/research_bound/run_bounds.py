#!/usr/bin/env python3
# Run lbound on every instance in refs.csv against its best reference route.
# usage: run_bounds.py OUT.csv WORKERS [lbound args...]
import concurrent.futures as cf, csv, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
out, workers, extra = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
best = {}
runs = {}
for r in csv.DictReader(open(HERE / "refs.csv")):
    key = (r["family"], r["file"])
    runs.setdefault(key, {})[r["tl"]] = float(r["points"])
    if key not in best or float(r["points"]) > best[key][1]:
        best[key] = (r["path"], float(r["points"]), r["route"])


def run(key):
    path, pts, route = best[key]
    line = subprocess.check_output([str(HERE / "lbound"), str(HERE / path), route, "--quiet", *extra], text=True).strip()
    return key, line


hdr = subprocess.check_output([str(HERE / "lbound"), "--header"], text=True).strip()
with cf.ThreadPoolExecutor(workers) as ex, open(out, "w") as f:
    f.write("family,file,v17_default,v17_32s," + hdr + "\n")
    for key, line in ex.map(run, sorted(best)):
        d = runs[key]
        f.write(f"{key[0]},{key[1]},{d.get('default', '')},{d.get('32', '')},{line}\n")
        f.flush()
        print(key[1], line.split(",")[5:7], flush=True)
