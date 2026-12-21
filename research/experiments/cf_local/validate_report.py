"""Readable validation from the recorded, unmodified scorer values."""

from pathlib import Path
import csv
import json
import sys

sys.path.insert(0, str(Path("../../tools").resolve()))
from cfbench import HERE, RESEARCH, sha

BASE = RESEARCH / "results/cf_local"
LABELS = {
    "legacy": "Old generator, 1.95 s",
    "oldlaw": "Old generator, new clock",
    "rebuilt": "Physical model A",
    "assigned": "Physical model B",
}


def data(name):
    with (BASE / (name + ".csv")).open() as f:
        return list(csv.DictReader(f))


def by(rows, *columns):
    v = {tuple(row[k] for k in columns): row for row in rows}
    assert len(v) == len(rows)
    return v


def rows(strings, table):
    out = ["| " + " | ".join(strings) + " |", "|---|" + "---:|" * (len(strings) - 1)]
    out.extend("| " + " | ".join(map(str, t)) + " |" for t in table)
    return "\n".join(out)


def n(x, d=3):
    return f"{float(x):.{d}f}"


def signed(x, d=3):
    return f"{float(x):+.{d}f}"


def report(preview=False):
    stages = "frozen" if preview else "both"
    models = list(LABELS)[: 3 if preview else 4]
    table = by(
        [r for r in data(stages + "_summary") if r["judge"] == "mean"], "model", "measure", "comparison"
    )
    effects = by(data(stages + "_effects"), "model", "comparison")
    errors = by(data(stages + "_mae"), "model", "control", "comparison")
    path = BASE / "validation.md"
    lines = []
    add = lines.append
    add("# Local timing and score validation")
    add(
        "Run the [paired benchmark](../../tools/cfbench/README.md) from the project root. The scorer evaluates real permutations. Scores receive no offsets, handicap terms or post-processing corrections. The user supplies Codeforces results. Only a returned judge result can establish 914."
    )
    selected = "rebuilt"
    if not preview:
        method = json.loads((BASE / "selection.json").read_text())
        assert sha(HERE / "profiles.json") == method["sha"]
        if method["choose"] == "prior":
            selected = "assigned"
        add(
            f"The default is **{LABELS[selected]}**. Its family file has SHA-256 `{method['sha']}`. The clock scales measured local work and draws shared CPU availability for all solvers on a given input. The scorer records a failed attempt as zero."
        )
        add("## Choosing the family generator")
        add(
            "Each model was evaluated on 100 additional cases with a common shuffle. Validation used five releases held outside fitting and six changes between releases. Each change was divided by the mean absolute error of predicting zero for it. Averaging the six resulting ratios gives 1 for a constant zero-change predictor. Smaller values are better. These changes share both cases and releases."
        )
        t = []
        for code, title in [("legacy", "Old generator"), ("lock", "Model A"), ("prior", "Model B")]:
            r = method["scores"][code]
            t.append([title, n(r["level"], 4), n(r["error_ratio"], 4), r["fail"]])
        add(
            rows(
                [
                    "Generator",
                    "Mean score error per case",
                    "Relative change error",
                    "Failures in selection arms",
                ],
                t,
            )
        )
        a, b = method["interval"]
        add(
            f"The [decision rule](../../experiments/cf_local/alternative.md) required B to reduce relative error by at least 3%, increase mean absolute level error by no more than .09 points and incur no additional failures. A minus B in relative error was {signed(method['advantage'], 4)}, with a 95% profile bootstrap interval of {signed(a, 4)} to {signed(b, 4)}. The selection and its replay excluded the v27b, v36, v36b and v36c score columns."
        )
    add("## Accuracy outside selection")
    add(
        "Two seeds produced 200 cases per method in eight panels of 25. The old generator uses the same input bytes for both timers. The two physical models use matching seeds and different parameters. This is a retrospective check against the reported 25 tests, whose input files are unavailable. For v36 and v36b, average both compilers within each test. The unlabeled pair is provisionally attributed to v36b. The v20 column uses the [original v20 submission](../../experiments/cf_local/identities.md)."
    )
    t = []
    for m in models:
        r = table[m, "level", "v27b"]
        cpu = table[m, "cpu", "v27b"]
        t.append(
            [
                LABELS[m],
                n(r["local"]),
                signed(r["bias"]),
                n(r["mae"]),
                n(r["rmse"]),
                n(r["corr"]),
                n(cpu["mae"]),
            ]
        )
    add(
        rows(
            [
                "v27b method",
                "Simulated total",
                "Signed bias",
                "Mean abs. error",
                "RMS error",
                "Correlation",
                "Time MAE (s)",
            ],
            t,
        )
    )
    s = errors[selected, "legacy", "v27b"]
    add(
        f"Compared with the old screen, the selected method reduced mean absolute v27b case error by {n(s['mae_improvement'])} points. The 95% paired profile interval is {n(s['interval_lo'])} to {n(s['interval_hi'])}. Absolute errors fell in {s['improved']} profiles and rose in {s['worsened']}. Opposite signed errors can cancel in the total."
    )
    detail = [
        r
        for r in data(stages + "_cases")
        if r["judge"] == "mean" and r["arm"] == "v27b" and r["model"] == selected
    ]
    assert len(detail) == 25
    outliers = sorted(detail, key=lambda r: -abs(float(r["error"])))[:3]
    add(
        "The largest v27b level misses were "
        + ", ".join("profile " + r["profile"] + " (" + signed(r["error"]) + ")" for r in outliers)
        + ". These labels are for diagnosis only. The solver has no access to profile IDs."
    )
    t = []
    for arm in ["v27b-v20", "v36-v27b", "v36b-v27b", "v36b-v36"]:
        s = effects[selected, arm]
        t.append(
            [
                arm,
                signed(s["reported"]),
                *[signed(effects[m, arm]["estimate"]) for m in models],
                n(s["mae"], 4),
                n(s["zero_mae"], 4),
            ]
        )
    add(
        rows(
            ["Difference", "Reported", "Old screen", "Old + clock", "A"]
            + ([] if preview else ["B"])
            + ["Default MAE", "Predict zero MAE"],
            t,
        )
    )
    reversals = []
    for pair in ["v27b-v20", "v36-v27b", "v36b-v27b", "v36b-v36"]:
        e = effects[selected, pair]
        if float(e["estimate"]) * float(e["reported"]) < 0:
            reversals.append(pair)
    if reversals:
        add("The default and the judge disagree on the sign of " + ", ".join(reversals) + ".")
    add(
        "A timer can reproduce average work and a generator can reproduce baseline difficulty while failing to predict response to a specific change. Compare the unadjusted paired differences, keep the v27b, v36c and v36d controls, and confirm the final candidate with new seeds and the default-time shadow set."
    )
    add("## v36c cross-check")
    p = data("first_physical")
    if (BASE / "physical_sensitivity.csv").is_file():
        p += data("physical_sensitivity")
    if (BASE / "confirmation.csv").is_file():
        p += data("confirmation")
    t = []
    for r in p:
        if r["group"] in ("onset01", "shh36c") or r["reported_build"] != "v36c-v27b":
            continue
        t.append(
            [
                r["group"],
                r["n"],
                signed(r["local"]),
                signed(r["official"]),
                n(r["mae"], 4),
                n(r["zero_mae"], 4),
                n(r["corr"]),
                r["errors"],
            ]
        )
    add(
        rows(
            [
                "v36c vs v27b",
                "Cases",
                "Local",
                "Reported",
                "MAE",
                "Predict zero MAE",
                "Correlation",
                "Failed attempts",
            ],
            t,
        )
    )
    add(
        "The core01 row used model A before the generator comparison. Keep the earlier 25-case default run separate. [The solver report](../v36c_analysis.md) gives its compiler results and release checks."
    )
    d=[]
    if (BASE / "v36d_crosscheck.csv").is_file():
        d += data("v36d_crosscheck")
    if (BASE / "physical_sensitivity.csv").is_file():
        d += data("physical_sensitivity")
    if d:
        add("## v36d cross-check")
        cols=("v36d-v27b","v36d-v36c")
        t=[]
        for r in d:
            if r["reported_build"] not in cols:
                continue
            t.append([r["group"],r["reported_build"],r["n"],signed(r["local"]),signed(r["official"]),
                      n(r["mae"],4),n(r["zero_mae"],4),n(r["corr"]),r["errors"]])
        add(rows(["Suite","Change","Cases","Local","Reported","MAE","Predict zero MAE","Correlation","Failed attempts"],t))
        add("The two compiler runs are paired observations on each official case. Neither v36d run entered the selection. All submitted runs and their uncertainty are in [the v36d report](../v36d_analysis.md).")
    add("## Reproduction")
    add(
        "See the [first protocol](../../experiments/cf_local/protocol.md), [second protocol](../../experiments/cf_local/alternative.md) and [GNU comparison](../../experiments/cf_local/gnu_readme.md). The raw evidence retains every scored permutation and hashed input recipe. To regenerate this report from the recorded tables, run `python3 validate_report.py` in `research/experiments/cf_local`."
    )
    text = "\n\n".join(lines) + "\n"
    if preview:
        return print(text[:350])
    path.write_text(text)
    print(path, sha(path))


if __name__ == "__main__":
    report("--preview" in sys.argv)
