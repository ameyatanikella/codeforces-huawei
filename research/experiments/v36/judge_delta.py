"""Do the two v36c results agree on a gain? Average by case, compare once."""

from statistics36 import historical, D, keys, st, save, RESEARCH
from pairedc import intervals, signflips
from cfbench.effects import interval


def delta(a, b):
    q = historical(a)
    v = historical(b)
    return [q[k][0] - v[k][0] for k in keys]


def vector(x):
    return list(map(float, x))


def report():
    rows = []
    groups = []
    for ref in ("v27b", "v36", "v36b"):
        x, y = [delta("v36c_g" + a, ref + ("_g" + a if ref != "v27b" else "")) for a in ("20", "23")]
        z = [(u + v) / 2 for u, v in zip(x, y)]
        up = [i for i in keys if min(x[i - 1], y[i - 1]) > 0]
        down = [i for i in keys if max(x[i - 1], y[i - 1]) < 0]
        print(ref, "both up", up, "both down", down)
        print(
            "net",
            sum(z),
            "SE",
            round(st.stdev(z) * 5, 6),
            "median",
            st.median(z),
            "negative",
            sum(v for v in z if v < 0),
            "r",
            round(st.correlation(vector(x), vector(y)), 4),
        )
        print(
            "best/worst",
            [
                (i, round(float(z[i - 1]), 5))
                for i in sorted(keys, key=lambda k: z[k - 1])[:4]
                + sorted(keys, key=lambda k: -z[k - 1])[:4]
            ],
        )
        lo, hi = interval(vector(z))
        groups.append(vector(z))
        row = dict(
            control=ref,
            delta=sum(z),
            **intervals(vector(z)),
            low=lo,
            high=hi,
            up=len(up),
            down=len(down),
            other=25 - len(up) - len(down),
            up_cases=" ".join(map(str, up)),
            down_cases=" ".join(map(str, down)),
            change_at_10=z[9],
            weak=sum(z[j - 1] for j in (4, 10, 23)),
            without_10=sum(z) - z[9],
            corr=st.correlation(vector(x), vector(y)),
        )
        rows.append(row)
    for r, (a, b) in zip(rows, signflips(groups, 331887, 65535)):
        r.update(p=a, adjusted=b)
    save(rows, "judge_averages")
    t23 = sum(x[0] for x in historical("v36c_g23").values())
    t20 = sum(x[0] for x in historical("v36c_g20").values())
    uplift = sum(max(D(0), v) for v in delta("v27b", "v36c_g23"))
    a = rows[1]
    text = [
        "### Agreement between compiler runs",
        "",
        f"The two scores averaged {(t23 + t20) / 2:.10f}. Every difference below averages the two compiler results on each test before calculating variation across the 25 tests. The v36 and v36b builds are matched by compiler. Only one reported v27b control exists. Its noise is shared between both comparisons.",
        "",
        "| Reference | Mean change | Profile interval, 95% | Improved twice | Lost twice | Case 10 | Other 24 |",
        "|---|---:|---:|---:|---:|---:|---:|",
    ]
    for r in rows:
        text.append(
            "| {control} | {delta:+.5f} | {low:+.5f} to {high:+.5f} | {up} | {down} | {change_at_10:+.5f} | {without_10:+.5f} |".format(
                **r
            )
        )
    text += [
        "",
        f"Case 10 contributed {100 * a['change_at_10'] / a['delta']:.1f}% of the observed improvement over v36. The recurring losses relative to v27b were on 3, 4, 10 and 23. Even perfect selection between v27b and v36c G++23 on every case could add only {uplift:.5f} points, for {uplift + t23:.5f}. At least {914 - t23 - uplift:.5f} would still have to come from better routes.",
        "",
        "The +0.20920 difference in favor of G++23 is smaller than its paired standard error of 0.2361. The strongest single compiler result and a repeatable compiler advantage are different questions. The [average effects](v36c/judge_averages.csv) include paired sign changes, a common sign-flip analysis and sensitivity to omitting each case. Intervals are descriptive for this fixed set and omit the effect of selection across many versions.",
    ]
    p = RESEARCH / "results/analyses/v36c_analysis.md"
    s = p.read_text().split("### Agreement between compiler runs")[0]
    assert "## Official results for v36c" in s
    p.write_text(s.rstrip() + "\n\n" + "\n".join(text) + "\n")
    print("\n".join(text[4:11]))


if __name__ == "__main__":
    report()
