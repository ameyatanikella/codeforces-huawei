#!/usr/bin/env python3
"""Re-measure chosen configurations on fresh seeds and N values (same three runs as search.py).

usage: confirm.py SEARCH.csv OUT.csv TOPK SEEDS WORKERS   (TOPK closest configs by rank.py's distance)
"""
import concurrent.futures as cf, csv, json, subprocess, sys
from pathlib import Path
import search

src, out, k, nseeds, workers = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5])
r = subprocess.run([sys.executable, str(Path(__file__).parent / "rank.py"), src, str(k)], capture_output=True, text=True)
cids = [line.split()[1] for line in r.stdout.splitlines()[1:]]
cfgs = {}
for row in csv.DictReader(open(src)):
    if row["cid"] in cids:
        cfgs[row["cid"]] = json.loads(row["cfg"])
(Path(__file__).parent / "tmp").mkdir(exist_ok=True)
Ns = [430, 445, 460, 475]
jobs = [(f"{cid}c", cfgs[cid], Ns[s % 4], 900000 + 100 * i + s) for i, cid in enumerate(cids) for s in range(nseeds)]
with cf.ThreadPoolExecutor(workers) as ex, open(out, "w") as f:
    w = csv.writer(f)
    w.writerow(["cid", "seed", "N", "cfg", "v4_18", "v17_20", "v17_05", "status"])
    for row in ex.map(search.job, jobs):
        w.writerow(row)
        f.flush()
