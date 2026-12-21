"""Measure unavoidable window contradictions at the cuts of a stored order."""

import os, csv, statistics as st, struct, collections as co
from pathlib import Path

D = Path(os.environ["D"])
g = co.defaultdict(list)
for r in csv.DictReader(open("ledger.csv")):
    if not r["arm"].startswith("trellis:"):
        continue
    stem = r["file"]
    n = int(stem.split("_N")[-1])
    if n < 50:
        continue
    data = D / stem.split("_")[0] / (stem + ".in")
    with data.open("rb") as stream:
        stream.seek(-min(16000, data.stat().st_size), 2)
        lo, hi = zip(*(map(int, line.split()) for line in stream.read().splitlines()[-n:]))
    with (D / "ledger" / (stem + "_" + r["arm"] + ".bin")).open("rb") as f:
        m = struct.unpack("i", f.read(4))[0]
        for a in range(20):
            f.seek(4 + (m * (2 * a + 1) // 40) * 1010)
            p = struct.unpack(str(n) + "h", f.read(2 * n))
            late = [0] * (n + 1)
            mass = 0
            events = 0
            for i, v in enumerate(p, 1):
                late[hi[v]] = max(late[hi[v]], i)
                events += int(i < lo[v] or i > hi[v])
            need = must = 0
            for i, v in enumerate(p, 1):
                need = max(need, lo[v])
                must = max(must, late[i])
                mass += int(need > i or must > i)
            g[a // 4].append((events, mass / n, mass > 0))
print("quintile rows mean_violations blocked_fraction any_blocked")
for k, v in sorted(g.items()):
    print(k, len(v), *[round(st.mean(x), 5) for x in zip(*v)])
