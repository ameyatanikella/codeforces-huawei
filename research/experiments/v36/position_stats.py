"""Check the actual price of initializing marginals and maintaining eligibility lists."""

import csv
import statistics as st
import sys
from collections import defaultdict
from pairedc import read_panel
from cfbench import OUT, sha


def usage(tag):
    p, observations = read_panel(tag)
    groups = defaultdict(dict)
    for row in observations:
        if row["arm"].startswith("v") or row["status"] != "OK":
            continue
        path = OUT / "runs" / tag / (row["file"] + "_" + row["arm"] + ".err")
        assert sha(path) == row["log_sha"]
        log = {
            line.split()[0]: line.split()[1:] for line in path.read_text().splitlines() if line.strip()
        }
        if "LOOP" not in log:
            continue
        it, ac, roots, ch, clos, tm = map(float, log["LOOP"])
        init, err, room, mem = map(float, log.get("POSITION", [0, 0, 0, 0]))
        groups[row["arm"]][row["file"]] = dict(
            init=1000 * init,
            error=err,
            occupancy=room,
            count=mem,
            chains=ch,
            roots=roots,
            closed=clos,
            trials=it,
            accepted=ac,
            rss=float(row["rss"]),
        )
    ref = groups["studyc"]
    out = []
    for name, values in sorted(groups.items()):
        scope = sorted(values.keys() & ref.keys())
        pts = {"name": name, "count": len(scope)}
        for key in (
            "init",
            "error",
            "occupancy",
            "chains",
            "roots",
            "closed",
            "trials",
            "accepted",
            "rss",
        ):
            samples = [values[k][key] for k in scope]
            pts[key] = st.fmean(samples)
            pts[key + "_max"] = max(samples)
            qty = sum(ref[k][key] for k in scope)
            pts[key + "_ratio"] = sum(samples) / qty if qty else 0.0
        out.append(pts)
    with open("cfstat/" + tag + "_usage.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(out[0]))
        w.writeheader()
        w.writerows(out)
    print("arm n initial_ms peak_ms error occupancy chain_ratio roots_ratio trial_ratio peak_rss")
    for r in out:
        print(
            r["name"],
            r["count"],
            *[
                round(r[k], 4)
                for k in (
                    "init",
                    "init_max",
                    "error",
                    "occupancy",
                    "chains_ratio",
                    "roots_ratio",
                    "trials_ratio",
                    "rss_max",
                )
            ],
        )


if __name__ == "__main__":
    usage(sys.argv[1])
