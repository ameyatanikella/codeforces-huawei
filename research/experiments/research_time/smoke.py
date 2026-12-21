#!/usr/bin/env python3
# Run a release-timed binary (no ROUTE_TL) on inputs; report CPU/wall time per run and scorer validity.
# usage: smoke.py BINARY WORKERS inst...
import concurrent.futures as cf, os, subprocess, sys, tempfile, time
from pathlib import Path

SCORE = Path(__file__).resolve().parent.parent / "research_v19" / "score"
binary, workers, insts = sys.argv[1], int(sys.argv[2]), sys.argv[3:]


def run(inst):
    env = dict(os.environ)
    env.pop("ROUTE_TL", None)
    with open(inst) as fi, tempfile.NamedTemporaryFile("w+", delete=False) as fo:
        t0 = time.time()
        p = subprocess.Popen([binary], stdin=fi, stdout=fo, stderr=subprocess.DEVNULL, env=env)
        _, status, ru = os.wait4(p.pid, 0)
        wall = time.time() - t0
        out = fo.name
    sc = subprocess.run([str(SCORE), inst, out], capture_output=True, text=True).stdout
    os.unlink(out)
    ok = "valid: yes" in sc
    pts = sc.split()[-1] if ok else "0"
    return inst, status, ru.ru_utime + ru.ru_stime, wall, ok, pts


rows = list(cf.ThreadPoolExecutor(workers).map(run, insts))
bad = [r for r in rows if r[1] != 0 or not r[4]]
cpu = [r[2] for r in rows]
wall = [r[3] for r in rows]
print(f"runs {len(rows)}  invalid/crashed {len(bad)}  cpu min {min(cpu):.3f} max {max(cpu):.3f}  wall max {max(wall):.3f}")
for r in bad:
    print("BAD", r)
