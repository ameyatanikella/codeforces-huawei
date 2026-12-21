"""Keep failure status in scored comparisons. Diagnostic rates require exposure."""

from factorc import analyze, read_panel
from cfbench import OUT, sha
from collections import defaultdict
import statistics as st

tag = "boundary01"
compare = {
    "price": [("w10", "w00"), ("w11", "w01")],
    "requests": [("w01", "w00"), ("w11", "w10")],
    "interaction": [(2, "w11", "w10"), (2, "w00", "w01")],
    "all_vs_idle": [("w11", "w00")],
    "idle_cost": [("w00", "counter")],
}
for v in ("w_v", "w_x", "w_b", "w_hi", "w_late", "w_focus"):
    compare["both_vs_" + v] = [("w11", v)]
p, rows = read_panel(tag)
stats = defaultdict(list)
for r in rows:
    if not r["arm"].startswith("w") or r["status"] != "OK":
        continue
    f = OUT / "runs" / tag / (r["file"] + "_" + r["arm"] + ".err")
    assert sha(f) == r["log_sha"]
    q = {x.split()[0]: x.split()[1:] for x in f.read_text().splitlines() if x.strip()}
    if "WALL" not in q:
        continue
    t, n, c, b, k, h = map(int, q["WALL"])
    assert t * int(r["file"].split("_N")[-1]) == n and 0 <= c + b <= n and k <= n and 0 <= h <= 20 * n
    if n and r["arm"] != "w_late":
        stats[r["arm"]].append([c / t, b / t, k / t, h / t])
print("arm,observed,breaches,hits,concentrated,charges_above_base")
for arm, x in sorted(stats.items()):
    print(arm, len(x), *[round(st.fmean(i), 2) for i in zip(*x)])
analyze(tag, compare)
