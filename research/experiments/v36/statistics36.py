"""Build a small judge dashboard from the immutable per-case records.

The 25 paired differences are the sampling units. Average within the case before
describing multiple compilers together. Judge comparisons only use reported points.
"""

import csv, statistics as st
from decimal import Decimal as D
from collections import defaultdict
from readout36c import ROOT, RESEARCH, save, FOLDER, FROZEN, SRC, sha
from pairedc import signflips, intervals
from cfbench.effects import interval
from cfbench.report import historical

keys = range(1, 26)
available = ["v27b", "v35b", "v36_g20", "v36_g23", "v36b_g20", "v36b_g23", "v36c_g20", "v36c_g23"]


def label(k):
    return k.replace("_g", " G++")


def paired(data, c, b):
    a = data[c]
    base = data[b]
    delta = {k: a[k][0] - base[k][0] for k in keys}
    whole = sum(delta.values())
    case = [float(v) for v in delta.values()]
    assert len(case) == 25
    low, high = interval(case)
    p = signflips([case], 581247, 65535)[0][0]
    w, l, t = (sum((v > 0) - (v < 0) == sign for v in delta.values()) for sign in [1, -1, 0])
    return dict(
        run=c,
        baseline=b,
        points=sum(a[k][0] for k in keys),
        delta=whole,
        **intervals(case),
        low95=low,
        high95=high,
        p=p,
        wins=w,
        losses=l,
        ties=t,
        avg_ms=st.mean(a[k][1] for k in keys),
        max_ms=max(a[k][1] for k in keys),
        peak_mb=max(a[k][2] for k in keys),
        weak3=sum(delta[k] for k in (4, 10, 23)),
        rest=whole - sum(delta[k] for k in (4, 10, 23)),
    )


def report():
    assert sha(SRC) == FROZEN["sha256"]
    names = defaultdict(dict)
    for r in csv.DictReader((RESEARCH / "results/official_results.csv").open()):
        tag, k = r["version"], int(r["test"])
        assert k not in names[tag], (k, tag)
        names[tag][k] = D(r["points"])
    ids = [a for a in available + ["v36d_g20","v36d_g23"] if a in names]
    data = {a: historical(a) for a in ids}
    totals = {k: sum(d.values()) for k, d in names.items() if set(d) == set(keys)}
    top = max(totals, key=totals.get)
    target = 914 - totals[top]
    ideal = sum(max(r[k] for r in names.values() if k in r) for k in keys)
    comp = []
    focus = []
    for a in ids[1:]:
        m = [paired(data, a, "v27b")]
        if "b_g" in a or "c_g" in a or "d_g" in a:
            m.append(paired(data, a, "v36_g" + a[-2:]))
        if "c_g" in a or "d_g" in a:
            m.append(paired(data, a, "v36b_g" + a[-2:]))
        if "d_g" in a:
            m.append(paired(data,a,"v36c_g"+a[-2:]))
        if a.endswith("g23") and a[:-2] + "20" in data:
            m.append(paired(data, a, a[:-2] + "20"))
        comp.extend(m)
        focus.append(m[0])
    save(comp, "judge_summary")
    cases = []
    for k in keys:
        row = dict(test=k)
        for h in ids:
            row[h] = data[h][k][0]
            if h != "v27b":
                row[h + "_delta"] = row[h] - row["v27b"]
                row[h + "_ms"] = data[h][k][1]
                row[h + "_mb"] = data[h][k][2]
        best = max((h for h in names if k in names[h]), key=lambda h: names[h][k])
        row.update(hindsight_best=best, hindsight_points=names[best][k])
        cases.append(row)
    save(cases, "judge_by_case")
    officials = [a for a in ids if "36c" in a]
    toptext = f"The best reported run is **{label(top)} at {totals[top]:.10f}**. "
    if target > 0:
        toptext += f"That leaves {target:.10f} points to reach 914, or {target / 25:.5f} per case."
    else:
        toptext += f"It cleared 914 by {-target:.10f}."
    s = [
        "# Multi-Agent Collaboration Routing · Judge results and local checks",
        "",
        toptext + " The v27b reference scored 911.7276417861.",
        "",
        "| Reported run | Total | Change vs v27b | W / L / T | Paired SE | Worst time | Peak MB |",
        "|---|---:|---:|---:|---:|---:|---:|",
    ]
    for t in focus:
        s.append(
            "| "
            + label(t["run"])
            + " | {points:.10f} | {delta:+.5f} | {wins} / {losses} / {ties} | {se:.4f} | {max_ms} ms | {peak_mb} |".format(
                **t
            )
        )
    s.append("")
    s.append(
        "The pair of unlabeled runs immediately after v36b is provisionally attributed to that file. Its average over both compilers lost 0.12374 points against v36. The paired standard error of this difference was 0.15367, computed after averaging inside each case. Both runs lost on cases 2, 8, 15, 17 and 21. The conclusions are descriptive because many versions were tried on these same cases."
    )
    s += [
        "",
        f"Taking the highest reported score separately on each case gives {ideal:.10f}. This hindsight calculation cannot be submitted. For details see [paired comparisons](research/results/v36c/judge_summary.csv), [scores by case](research/results/v36c/judge_by_case.csv) and [original rows](research/results/official_results.csv).",
        "",
        "## v36c test release",
        "",
        "The [compact file](versions/compact/v36c.cpp) uses 64,534 bytes with CRLF. The [archived source](research/experiments/v36/release/v36c.cpp) has one fewer space. The [study](research/results/analyses/v36c_analysis.md) describes the prefix search and the transition to deeper repairs. The [local runner](research/tools/cfbench/README.md) keeps controls on the same inputs.",
    ]
    if "v36d_g23" in data and "v36d_g20" in data:
        start=s.index("## v36c test release")
        s[start:start]=[
            "## v36d test release",
            "",
            "The [submission](versions/compact/v36d.cpp) optimizes two rotations around one connection. Both reports passed all 25 cases. G++20 gained .39867 over the corresponding v36c run, while G++23 lost .46222. The mean difference was −.03178 and its paired standard error was .20787. Test 23 accounted for 76% of the difference between the two v36d runs. Keep both releases as controls. See the [test report](research/results/analyses/v36d_analysis.md) and [per-case records](research/results/v36d/judge_by_case.csv).",
            "",
        ]
    if not officials:
        s += ["", "No Codeforces score has been recorded for v36c yet."]
    rows = list(csv.DictReader((FOLDER / "summary.csv").open()))
    s += [
        "",
        "| Local set against v27b | Cases | Change per 25 | Profile interval, 95% | W / L / T |",
        "|---|---:|---:|---:|---:|",
    ]
    for r in rows:
        if r["baseline"] != "v27b":
            continue
        s.append(
            f"| {r['label']} ({r['source']}) | {r['n']} | {float(r['delta']):+.4f} | {float(r['low']):+.4f} to {float(r['high']):+.4f} | {r['wins']} / {r['losses']} / {r['ties']} |"
        )
    s += [
        "",
        "The onset01 screen was used to choose the build. The shh cases have been used before. The profile intervals describe variation in the local case mix. Codeforces can give different results.",
        "",
        "---",
        "",
    ]
    file = ROOT / "stats.md"
    text = file.read_text()
    start = text.index("# Multi-Agent Collaboration Routing · Judge results through v34")
    file.write_text("\n".join(s) + "\n" + text[start:])
    print(toptext)
    if not officials:
        return
    b = [
        "## Official results for v36c",
        "",
        "All 25 cases passed in each recorded run. The comparisons use the 25 matched case IDs. The standard error measures sensitivity to variation across cases. It cannot measure run-to-run timing noise on these fixed inputs.",
        "",
        "| Compiler | Score | Reference | Change | Paired SE | W / L / T | Cases 4, 10, 23 | Other 22 |",
        "|---|---:|---|---:|---:|---:|---:|---:|",
    ]
    for h in comp:
        if h["run"] not in officials:
            continue
        b.append(
            "| G++"
            + h["run"][-2:]
            + " | {points:.10f} | ".format(**h)
            + label(h["baseline"])
            + " | {delta:+.5f} | {se:.4f} | {wins} / {losses} / {ties} | {weak3:+.5f} | {rest:+.5f} |".format(
                **h
            )
        )
    b += [
        "",
        "Cases 4, 10 and 23 were selected from the previous v36b comparison before this release.",
        "",
        "[Per-case totals and differences](v36c/judge_by_case.csv) and [full comparisons](v36c/judge_summary.csv).",
    ]
    for a in officials:
        drops = sorted(keys, key=lambda k: names[a][k] - names["v27b"][k])[:3]
        b += [
            "",
            f"{label(a)} peaked at {max(item[1] for item in data[a].values())} ms and {max(item[2] for item in data[a].values())} MB. The three smallest changes from v27b were "
            + ", ".join(f"#{k} ({names[a][k] - names['v27b'][k]:+.5f})" for k in drops)
            + ".",
        ]
    doc = RESEARCH / "results/analyses/v36c_analysis.md"
    doc.write_text(
        doc.read_text().split("## Official results for v36c")[0].rstrip() + "\n\n" + "\n".join(b) + "\n"
    )
    print("\n".join(b))


if __name__ == "__main__":
    report()
