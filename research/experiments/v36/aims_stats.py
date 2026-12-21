from factorc import read_panel, analyze
from cfbench import OUT, sha
import statistics as st
from collections import defaultdict


def check():
    tag = "aim02"
    plan, x = read_panel(tag)
    counts = defaultdict(list)
    for r in x:
        if r["status"] != "OK" or int(r["file"].split("_N")[-1]) < 50:
            continue
        if r["arm"] != "counter" and not r["arm"].startswith("a"):
            continue
        if r["arm"] == "aimslotb":
            continue
        f = OUT / "runs" / tag / (r["file"] + "_" + r["arm"] + ".err")
        assert sha(f) == r["log_sha"]
        q = {v.split()[0]: v.split()[1:] for v in f.read_text().splitlines() if v.strip()}
        if "LOOP" not in q:
            continue
        steps, ok, starts, total, hit, clock = map(float, q["LOOP"])
        if r["arm"] not in ("counter", "aimone", "aimlen"):
            n, k = map(int, q["PLACED"])
            assert n == min(24, (int(steps) + 32767) // 32768), (n, k, steps, r)
            assert k == ((int(steps) + 32767) // 32768) % 24
        counts[r["arm"]].append([steps / clock, starts / clock, total / clock, hit / clock])
    print("iter/second,starts,entries,closures per second for valid instrumented timings")
    for arm, rows in sorted(counts.items()):
        print(arm, len(rows), *[round(st.fmean(c)) for c in zip(*rows)])
    analyze(
        tag,
        {
            "paired_ranks": [("a10", "a00"), ("a11", "a01")],
            "former_position": [("a01", "a00"), ("a11", "a10")],
            "combined": [("a11", "a00")],
            "interaction": [(2, "a11", "a01"), (2, "a00", "a10")],
            "drift": [("a11", "a_prior")],
            "prior": [("a11", "a_shift")],
            "direction": [("a11", "a_reverse")],
            "predict_length": [("a_len", "a11"), ("aimlen", "aimone")],
            "standalone": [("aimone", "counter")],
            "v36c": [("aimslotb", "statwalk")],
            "overhead": [("a00", "counter")],
        },
    )


if __name__ == "__main__":
    check()
