"""Conditional probabilities for wall pressure. All predictors from a single early interval."""

import math, struct, statistics as st
from wallstats import D, bisect, windows, endpoint, csv, co


def record(path):
    code = path.name.split("_thermalpath")[0]
    n = int(code.split("_N")[-1])
    if n < 200:
        return
    box = windows(code, n)
    other = path.with_name(path.stem + ":ROUTE_RNG=93871.bin")
    act, _ = endpoint(path)
    ref, _ = endpoint(other)
    ticks = [
        float(line.split()[2]) for line in path.with_suffix(".err").open() if line.startswith("EPOCH ")
    ]
    bins = []
    layout = struct.Struct("<" + str(n) + "h")
    with path.open("rb") as f:
        for t in [0.24, 0.44, 0.64, 0.84]:
            use = [[0, 0, 0] for _ in range(n)]
            for a in range(16):
                idx = bisect.bisect_left(ticks, t + (0.00875 * a))
                if idx == len(ticks):
                    return
                f.seek(idx * layout.size)
                seq = layout.unpack(f.read(layout.size))
                for i, j in enumerate(seq, 1):
                    lo, hi = box[j]
                    d = min(hi - i, i - lo)
                    if d <= 1:
                        use[j][min(1, max(-1, d)) + 1] += 1
            bins.append(use)
    for t in range(3):
        for j, ((v, h, k), (u, b, g)) in enumerate(zip(bins[t], bins[t + 1])):
            lo, hi = box[j]
            if lo == hi or (lo == 1 and hi == n):
                continue
            yield dict(
                profile=code.split("_")[1],
                time=t,
                v=v,
                h=h,
                d=k,
                breach=u,
                binding=b,
                our=int(act[j] in box[j]),
                other=int(ref[j] in box[j]),
            )


def run():
    totals = co.defaultdict(list)
    clusters = co.defaultdict(list)
    for path in sorted((D / "drift1").glob("*_thermalpath.bin")):
        for r in record(path):
            x = r["v"]
            y = r["h"]
            g = 0 if not x else 1 if x <= 2 else 2 if x <= 5 else 3
            h = 0 if y <= 1 else 1 if y <= 5 else 2
            data = [r["breach"] > 0, r["breach"] / 16, r["binding"] / 16, r["our"], r["other"]]
            totals[g, h].append(data)
            clusters[r["profile"], g, h].append(data)
    header = [
        "bin_viol",
        "bin_touch",
        "count",
        "any_fail",
        "fail_fraction",
        "legal_atwall",
        "atwall_own",
        "atwall_independent",
        "families",
        "interval",
    ]
    with open("cfstat/wallrisk.csv", "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(header)
        print(*header)
        for (g, h), rows in sorted(totals.items()):
            y = [
                st.fmean(v[1] for v in group)
                for (profile, i, j), group in clusters.items()
                if (i, j) == (g, h)
            ]
            row = [
                g,
                h,
                len(rows),
                *[st.fmean(v) for v in zip(*rows)],
                len(y),
                1.96 * st.stdev(y) / math.sqrt(len(y)) if len(y) > 1 else None,
            ]
            w.writerow(row)
            print(*[round(v, 4) if isinstance(v, float) else v for v in row])


if __name__ == "__main__":
    run()
