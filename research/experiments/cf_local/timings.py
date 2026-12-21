"""Timing diagnostics on complete or ongoing batches. No score-based selection."""

import collections
import csv
import statistics as st
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import OUT


def show(tag):
    groups = collections.defaultdict(list)
    with (OUT / "runs" / tag / "scores.csv").open() as f:
        for row in csv.DictReader(f):
            groups[row["arm"]].append(row)
    print("arm n failed real_cpu dur wall_max virtual_process sd virtual_wall rss_peak")
    for k, g in sorted(groups.items()):

        def data(f):
            return [float(x[f]) for x in g]

        print(
            k,
            len(g),
            sum(x["status"] != "OK" for x in g),
            *[
                round(y, 4)
                for y in (
                    st.mean(data("cpu")),
                    st.mean(data("time")),
                    max(data("time")),
                    st.mean(data("reported_cpu")),
                    st.pstdev(data("reported_cpu")),
                    st.mean(data("virtual_wall")),
                    max(data("rss")),
                )
            ],
        )


if __name__ == "__main__":
    for tag in sys.argv[1:]:
        print(tag)
        show(tag)
