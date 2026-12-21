"""Append one user-supplied 25-case release result after a duplicate and format check."""

import argparse, csv, statistics as st, sys
from pathlib import Path
from decimal import Decimal

sys.path.insert(0, str(Path("../../tools").resolve()))
from cfbench.report import historical
from cfbench import RESEARCH


def record(tag, raw):
    assert tag in ("v36c_g20", "v36c_g23")
    from identity36c import verify_release

    verify_release()
    data = historical(str(raw.resolve()))
    assert set(data) == set(range(1, 26))
    fn = RESEARCH / "results/official_results.csv"
    before = list(csv.DictReader(fn.open()))
    if any(r["version"] == tag for r in before):
        if data != historical(tag):
            raise ValueError("An existing result has a different value. Keep both with distinct IDs.")
    else:
        with fn.open("a", newline="") as out:
            writer = csv.writer(out)
            for i, (v, ms, mb) in sorted(data.items()):
                writer.writerow([tag, i, ms, mb, f"{v:.10f}"])
        assert historical(tag) == data
    t = sum(q[0] for q in data.values())
    print(
        tag, t, "gap", Decimal(914) - t, "max ms/MB", *[max(q[i] for q in data.values()) for i in (1, 2)]
    )
    for key in ("v27b", tag.replace("36c", "36"), tag.replace("36c", "36b"), "v36_g23"):
        base = historical(key)
        d = {j: data[j][0] - b[0] for j, b in base.items()}
        print(
            "vs",
            key,
            sum(d.values()),
            [sum((v > 0) - (v < 0) == s for v in d.values()) for s in (1, -1, 0)],
            "SE",
            round(st.stdev(d.values()) * 5, 6),
            "most negative",
            sorted(d.items(), key=lambda p: p[1])[:4],
        )


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("tag")
    p.add_argument("raw", type=Path)
    a = p.parse_args()
    record(a.tag, a.raw)
