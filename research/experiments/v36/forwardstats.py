from factorc import analyze, read_panel, st, csv
from cfbench import OUT, sha
from collections import defaultdict

tag = "dualsplit01"
p, records = read_panel(tag)
metrics = defaultdict(list)
rows = []
labels = "reverse_won forward_won reverse_miss forward_miss completed simple pair multiple legal repair".split()
for r in records:
    if not r["arm"].startswith("f") or r["status"] != "OK":
        continue
    f = OUT / "runs" / tag / (r["file"] + "_" + r["arm"] + ".err")
    assert sha(f) == r["log_sha"]
    q = {x.split()[0]: x.split()[1:] for x in f.read_text().splitlines() if x.strip()}
    if "DIVIDE" not in q:
        continue
    d = list(map(int, q["DIVIDE"]))
    m = list(map(int, q["FORWARD"]))
    assert sum(m[:2]) == d[4] == sum(d[5:8]) and sum(m) <= d[0]
    fields = m + [d[3]] + d[5:]
    metrics[r["arm"]].append(fields)
    rows.append(dict(file=r["file"], arm=r["arm"], **dict(zip(labels, fields))))
with open("cfstat/" + tag + "_usage.csv", "w", newline="") as f:
    w = csv.DictWriter(f, list(rows[0]))
    w.writeheader()
    w.writerows(rows)
print("arm n", *labels)
for name, x in sorted(metrics.items()):
    print(name, len(x), *[round(st.fmean(v), 1) for v in zip(*x)])
ct = {
    "forward": [("f1", "f0")],
    "reverse": [("f2", "f0")],
    "both": [("f3", "f0")],
    "side": [("f1", "f2")],
    "both_vs_old": [("f3", "splitbeam")],
    "idle": [("f0", "counter")],
}
for i, name in enumerate("small cheap reduced late deterministic".split(), 4):
    ct[name] = [("f" + str(i), "f3")]
analyze(tag, ct)
