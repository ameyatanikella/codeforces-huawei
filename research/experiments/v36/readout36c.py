"""Generate comparable panels for the exact published v36c bytes. Do not project an official score."""

import argparse, csv, statistics as st, json
from pairedc import read_panel, measure, intervals
from cfbench import RESEARCH, ROOT, sha

FOLDER = RESEARCH / "results/v36c"
from identity36c import REFERENCE as SRC, verify_release

READ = RESEARCH / "sources/former_names/solver_v36c.cpp"
FROZEN = json.load(open("v36c.lock.json"))


def save(rows, name):
    FOLDER.mkdir(parents=True, exist_ok=True)
    with open(FOLDER / (name + ".csv"), "w", newline="") as w:
        writer = csv.DictWriter(w, list(rows[0]))
        writer.writeheader()
        writer.writerows(rows)


def summary(tags, arm, label, original=False, *, frozen=FROZEN, refs=("v27b", "v36", "v36b", "v20")):
    data = [(t, *read_panel(t)) for t in tags]
    candidate = frozen["readable_sha256"] if original else frozen["sha256"]
    all_rows = []
    modes = set()
    for t, p, r in data:
        source = {row["name"]: row["source_sha"] for row in p["arms"]}
        assert source[arm] == candidate
        for ref in ("v27b", "v20", "v36", "v36b"):
            assert source[ref] == sha(ROOT / "versions/compact" / (ref + ".cpp"))
        modes.add((p["mode"], p["share"], p["toolchain"]["standard"], p["toolchain"]["engine"]))
        all_rows.extend(a for a in r if a["arm"] == arm)
    assert len(modes) == 1
    mode, share, std, engine = modes.pop()
    maxTime = max(float(v["time"]) for v in all_rows)
    maxCpu = max(float(v["virtual_cpu"]) for v in all_rows)
    maxRss = max(float(v["rss"]) for v in all_rows)
    records = []
    detail = []
    for ref in refs:
        x, cases = measure(data, arm, ref)
        groups = [x["profile_deltas"][str(i)] for i in range(1, 26)]
        assert len(groups) == 25
        a, b = x["profile_bootstrap95"]
        per = intervals(groups)
        extreme = sorted(cases, key=lambda j: j["delta"])
        valid = [j["delta"] for j in cases if j["status"] == j["baseline_status"] == "OK"]
        record = dict(
            ok_pairs=len(valid),
            ok_sum=sum(valid),
            label=label,
            source="readable" if original else "compact",
            arm=arm,
            baseline=ref,
            mode=mode,
            toolchain=engine + std,
            share=share,
            n=len(cases),
            fail=x["status_failures"],
            control_fail=x["control_failures"],
            wall_peak=maxTime,
            cpu_peak=maxCpu,
            rss_peak=maxRss,
            **x["per25"],
            **per,
            low=a,
            high=b,
            wins=x["WLT"][0],
            losses=x["WLT"][1],
            ties=x["WLT"][2],
            panels_up=x["panels_up"],
            panels=len(x["panel_deltas"]),
            worst=extreme[0]["delta"],
            worst_file=extreme[0]["file"],
            best=extreme[-1]["delta"],
            best_file=extreme[-1]["file"],
        )
        assert abs(record["delta"] - sum(record[k] for k in ("gain", "cost", "risk", "failure"))) < 1e-6
        records.append(record)
        for j in cases:
            detail.append(dict(label=label, **j))
    return records, detail


def render(rows):
    header = [
        "## Compact release validation",
        "",
        "The optimized local C++20 and C++23 builds and the readable source produced identical output bytes on 120 small inputs. All 360 outputs matched the exact optimum computed across 4,582,246 topologically and positionally feasible permutations. On randomized data the internal audit also checked 175 history optimizations, 252 small beams and 7,915 repairs. Both public examples passed in the Linux x86-64 GCC 13.2 C++20 and GCC 14.2 C++23 builds. The portable builds emulate the Windows process timer. The actual Codeforces machine remains unobserved.",
        "",
        "A separate native execution of the default release on shh_03_N497 used 4.67 s of wall time, 38,731,776 bytes maximum resident memory and was scored valid. See [the full measurement](../experiments/v36/peak_v36c.log) and [build log](../experiments/v36/release36c.log).",
        "",
        "All rows below compare matched inputs. The first number is the score earned by this build. The intervals resample profile groups and do not include error in the generator, differences between processors, or the search over candidates. The older shh panel is a repeated benchmark. It ran with unmodified release clocks and defaults. Other panels are generated and timed in the simulator. Totals from different case sets have different difficulty.",
        "",
        "| Set | Cases | Per 25 | Control | Difference | 95% interval | W/L/T | Quality | Token | Risk | Failed candidate / control |",
        "|---|---:|---:|---|---:|---:|---:|---:|---:|---:|---:|",
    ]
    for r in rows:
        if r["source"] == "readable":
            continue
        header.append(
            "| {label} | {n} | {points:.4f} | {baseline} | {delta:+.4f} | {low:+.4f} to {high:+.4f} | {wins}/{losses}/{ties} | {gain:+.4f} | {cost:+.4f} | {risk:+.4f} | {fail} / {control_fail} |".format(
                **r
            )
        )
    failures = [r for r in rows if r["fail"] + r["control_fail"] > 0 and r["source"] == "compact"]
    if failures:
        header.extend(
            [
                "",
                "A time limit loss makes the raw score difference much larger than a normal routing improvement. The following sensitivity analysis includes only cases where both builds returned on time. The values are sums across the remaining cases, with no rescaling.",
                "",
            ]
        )
        for r in failures:
            header.append(
                "- {label} against {baseline} gained {ok_sum:+.4f} over {ok_pairs} of {n} valid pairs.".format(
                    **r
                )
            )
    from reference_noise import outcomes

    control, hashes = outcomes()
    totals = [sum(v) for v in control.values()]
    best = max(totals)
    reference = st.mean(totals)
    t = next(x["points"] for x in rows if x["label"] == "shh" and x["baseline"] == "v27b")
    header.extend(
        [
            "",
            "### How much did the baseline move?",
            "",
            f"Eight default-time v27b runs on the same shh cases averaged {reference:.4f}. Their standard deviation was {st.stdev(totals):.4f}, with totals from {min(totals):.4f} to {best:.4f}. The single v36c total was {t - reference:+.4f} against this mean and {t - best:+.4f} against the highest of the eight. The simultaneous control remains the main comparison. These historical runs share all inputs, so they do not provide eight independent tests of generalization. The [raw timing comparison](../experiments/v36/cfstat/repeat_shh.csv) also shows where the output changed most.",
        ]
    )
    header.extend(
        [
            "",
            "[Panel summary](v36c/summary.csv) and [input-level effects](v36c/comparisons.csv). Failure rows, if any, stay at zero. The contribution from a failure is recorded separately.",
            "",
        ]
    )
    return "\n".join(header)


def main(a):
    verify_release()
    assert sha(SRC) == FROZEN["sha256"] and sha(READ) == FROZEN["readable_sha256"]
    groups = [("onset01", ["onset01"], "blue2", True), ("shh", ["shh36c"], "v36c", False)]
    if a.core:
        groups.append(("core01", ["core01"], "blue2", False))
    for item in a.extra:
        name, arm, tags = item.split(":")
        groups.append((name, tags.split(","), arm, False))
    rows = []
    events = []
    for label, tags, arm, dev in groups:
        r, s = summary(tags, arm, label, dev)
        rows.extend(r)
        events.extend(s)
    save(rows, "summary")
    save(events, "comparisons")
    text = render(rows)
    doc = RESEARCH / "results/analyses/v36c_analysis.md"
    source = doc.read_text().split("## Compact release validation")[0].rstrip()
    tail = doc.read_text().partition("## Official results for v36c")[2]
    doc.write_text(source + "\n\n" + text + ("\n## Official results for v36c" + tail if tail else ""))
    print("\n".join(x for x in text.splitlines() if x.startswith("| ") and "v27b" in x))


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--core", action="store_true")
    ap.add_argument("--extra", nargs="+", default=[])
    main(ap.parse_args())
