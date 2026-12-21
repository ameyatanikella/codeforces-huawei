"""What size of paired change could a good reference clock draw hide on shh?"""

from pairedc import read_panel
import csv, math, statistics as st


def outcomes():
    sets = "standard1 checkpoint graphfull stagecheck1 standard2 graphredo checkhist".split()
    rows = {k: list(csv.DictReader(open(k + ".csv"))) for k in sets}
    rows["shh36c"] = read_panel("shh36c")[1]
    scores = {}
    hashes = {}
    for k, r in rows.items():
        x = {q["file"]: q for q in r if q["arm"] == "v27b"}
        assert len(x) == 25 and all(
            row["valid"] == "1"
            and row["seed" if k == "shh36c" else "tl"] == ("default" if k == "shh36c" else "full")
            for row in x.values()
        )
        assert all(float(row["time"]) < 5 for row in x.values())
        scores[k] = [float(x[f]["points"]) for f in sorted(x)]
        hashes[k] = [x[f]["sha256"] for f in sorted(x)]
    return scores, hashes


def main():
    scores, hashes = outcomes()
    totals = [sum(row) for row in scores.values()]
    sd = st.stdev(totals)
    mean = st.mean(totals)
    grouped = list(zip(*scores.values()))
    variants = list(zip(*hashes.values()))
    variances = [st.variance(row) for row in grouped]
    report = [
        dict(
            cases=i + 1,
            versions=len(set(h)),
            sd=math.sqrt(v),
            share=v / sum(variances),
            range=max(x) - min(x),
            **{t: q for t, q in zip(scores, x)},
        )
        for i, (x, v, h) in enumerate(zip(grouped, variances, variants))
    ]
    with open("cfstat/repeat_shh.csv", "w", newline="") as f:
        w = csv.DictWriter(f, list(report[0]))
        w.writeheader()
        w.writerows(report)
    print("runs mean observedSD SD_independent min max best-minus-average")
    print(
        len(totals),
        *[
            round(a, 6)
            for a in [mean, sd, sum(variances) ** 0.5, min(totals), max(totals), max(totals) - mean]
        ],
    )
    print("test distinct sd fraction")
    for row in sorted(report, key=lambda x: -x["sd"])[:6]:
        print(row["cases"], row["versions"], round(row["sd"], 6), round(row["share"], 4))
    print("empirical one-run paired timing effect, all observed pairs")
    gaps = sorted(abs(x - y) for i, x in enumerate(totals) for y in totals[:i])
    print(len(gaps), st.median(gaps), gaps[-2], gaps[-1])
    print("best-of-k upward shift under independent resampling of full panels")
    for k in (1, 2, 4, 8):
        a = sorted(totals)
        print(
            k,
            round(
                sum(x * (((j + 1) / len(a)) ** k - (j / len(a)) ** k) for j, x in enumerate(a)) - mean, 6
            ),
        )


if __name__ == "__main__":
    main()
