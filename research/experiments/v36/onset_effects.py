"""Factor comparisons for the first transition screen. Secondary, exploratory results."""

from pairedc import read_panel, signflips, intervals
import csv, statistics as st, collections as co

comps = [
    ("new_vs_depth469", "O3", "O0"),
    ("new_vs_depth350", "O3", "O1"),
    ("new_vs_depth245", "O3", "O2"),
    ("turn_vs_new", "O4", "O3"),
    ("dynamic_vs_fixed", "O3 O4 O5", "O1 O2"),
    ("earlier_static", "O1 O2", "O0"),
    ("travel", "O6 O7 O9", "O3 O0 O8"),
    ("contacts", "O3 O6 O2 counter", "O8 O9 O10 adjusted"),
    ("fused", "adjusted", "v36"),
    ("indexed", "blue0", "adjusted"),
    ("indexed_dynamics", "blue1", "blue0"),
    ("wider", "blue2", "blue1"),
    ("wide_vs_nominal", "blue2", "O9"),
    ("instrument", "O0", "counter"),
]


def main():
    p, rows = read_panel("onset01")
    table = co.defaultdict(dict)
    for q in rows:
        k = q["profile"], q["sibling"]
        table[k][q["arm"]] = float(q["points"])
    assert len(table) == 50
    output = []
    samples = []
    for name, A, B in comps:
        d = co.defaultdict(list)
        for (i, j), row in table.items():
            should = lambda s: st.mean(row[k] for k in s.split())
            d[i].append(should(A) - should(B))
        profile = [st.mean(d[str(i)]) for i in range(1, 26)]
        output.append(dict(effect=name, difference=sum(profile), **intervals(profile)))
        samples.append(profile)
    for row, (p, b) in zip(output, signflips(samples, 8741349, 32767)):
        row.update(p=p, adj=b)
    with open("cfstat/onset01_factors.csv", "w") as f:
        w = csv.DictWriter(f, list(output[0]))
        w.writeheader()
        w.writerows(output)
    print("effect delta se lo-LOO hi-LOO profiles+ profiles- p Adj")
    for row in output:
        print(
            row["effect"],
            *[
                round(row[k], 4)
                for k in (
                    "difference",
                    "se",
                    "loo_min",
                    "loo_max",
                    "profile_wins",
                    "profile_losses",
                    "p",
                    "adj",
                )
            ],
        )
    with open("cfstat/onset01_stages.csv") as f:
        source = list(csv.DictReader(f))

    def stats(a, k):
        v = [float(r[k]) for r in source if r["arm"] == a and float(r["Miters"]) > 0]
        return (st.mean(v), st.median(v), st.stdev(v))

    for label in ["adjusted", "counter", "O0", "O1", "O2", "O3", "O4", "O5", "O6", "O8", "O9", "O10"]:
        z = stats(label, "trigger")
        print(
            label,
            *[
                round(y, 4)
                for y in z
                + tuple(stats(label, k)[0] for k in ("Mrate", "chains", "hit", "success", "net", "beam"))
            ],
        )


if __name__ == "__main__":
    main()
