"""Calibrate work per process-CPU second on the built-in v11 instance."""

import csv
import json
import os
import platform
import re
import statistics
import subprocess
from pathlib import Path

from . import HERE, RESEARCH, sha, write_json

# Historical calibration runs, independent of the held-out results.
PROBES = RESEARCH / "experiments/calib"
ANCHOR = {"base": (16430000, 1.641), "o3": (16880000, 1.828)}
MEM_TARGET_NS = (10.81 + 10.62) / 2


def probe_path(tc):
    return tc.directory / "speed.json"


def clean_env():
    return {
        k: v
        for k, v in os.environ.items()
        if not k.startswith(("ROUTE_", "CF_"))
        and k not in ("LOG", "DOSE", "PLAN", "VECTOR", "SAVE", "BATCHFILE", "TUTOR")
    }


def make_probes(tc):
    programs = {
        k: tc.compile(
            PROBES / ("probe_v11_" + k + ".cpp" if k != "mem" else "probe_mem.cpp"), "probe-" + k
        )
        for k in ("base", "o3", "mem")
    }

    programs["work"] = tc.compile(HERE / "cf36_timing.cpp", "cf36work", flags=tc.flags + ["-DMOCK_WIN"])
    return programs


def timing_data(text):
    s = next((q for q in text.splitlines() if q.startswith("CF36timing ")), None)
    if not s:
        raise ValueError("Missing CF36timing line.")
    d = dict(re.findall(r"(\w+)=([a-zA-Z0-9.]+)", s))
    if (
        d.get("build") != "1"
        or d.get("work") != "6291456"
        or d.get("scans") != "128"
        or not d.get("hash")
    ):
        raise ValueError("The fixed-work probe stopped early or has a different build.")
    if not 0 < float(d["walk"]) < 5 or not 0 < float(d["beam"]) < 5:
        raise ValueError("Invalid CPU measurement")
    return d


def calibrate(tc, reps=3, reference=None):
    if not 1 <= reps <= 21:
        raise ValueError("probe repetitions must be between 1 and 21")
    programs = make_probes(tc)
    trials = []
    for i in range(reps):
        for k in ["base", "o3", "mem", "work"] if i % 2 == 0 else ["work", "mem", "o3", "base"]:
            p = subprocess.run(
                [programs[k]],
                input="",
                text=True,
                capture_output=True,
                timeout=25,
                env=clean_env(),
                check=True,
            )
            if k == "work":
                trials.append(dict(probe=k, repeat=i, raw=p.stdout.strip()))
                continue
            if k == "mem":
                ns = list(map(float, re.findall(r"u32\s+n=500\b[^\n]*?ns/iter=\s*(\d+\.\d+)", p.stdout)))
                if len(ns) != 2:
                    raise RuntimeError(p.stdout)
                rate = MEM_TARGET_NS / statistics.mean(ns)
            else:
                d = dict(re.findall(r"(\w+)=(-?[.\d]+)", p.stdout))
                it, secs = ANCHOR[k]
                rate = (float(d["main_iters"]) / float(d["process_cpu"])) / (it / secs)
                if float(d["main_iters"]) <= 0 or float(d["process_cpu"]) < 1.5:
                    raise RuntimeError("Probe under excessive external contention. " + p.stdout)
            trials.append(dict(probe=k, repeat=i, rate=rate, raw=p.stdout.strip()))
    rates = {
        k: statistics.median(t["rate"] for t in trials if t["probe"] == k)
        for k in programs
        if k != "work"
    }
    # The base probe is the directly measured -O2 solver. Report the other
    # two as sensitivity checks, without assuming an unknown cache fraction.
    report = dict(
        toolchain=tc.metadata(),
        host=platform.node(),
        processor=platform.machine(),
        refs="research/experiments/research_v11/README.md and calib/probe_mem_results.txt",
        reference_compiler="G++20",
        rate=rates["base"],
        by_probe=rates,
        trials=trials,
        binary_hashes={k: sha(p) for k, p in programs.items()},
    )
    if reference:
        other = [
            timing_data(t)
            for t in Path(reference).read_text().splitlines()
            if t.startswith("CF36timing ")
        ]
        local = [timing_data(t["raw"]) for t in trials if t["probe"] == "work"]
        if not other or len({t["hash"] for t in other + local}) != 1:
            raise ValueError("Fixed workload hash mismatch")
        ratios = {
            k: statistics.median(float(x[k]) for x in other)
            / statistics.median(float(x[k]) for x in local)
            for k in ("walk", "beam")
        }
        # Match the amount of work in an ~80% walk and ~20% beam budget.
        report["rate"] = 1 / (0.8 / ratios["walk"] + 0.2 / ratios["beam"])
        report["workload"] = dict(records=other, ratios=ratios)
        report["reference_compiler"] = "Custom Invocation for " + tc.standard
    if not 0.1 < report["rate"] < 30:
        raise RuntimeError(report)
    write_json(probe_path(tc), report)
    print(
        tc.tag,
        "work ratios",
        {k: round(v, 3) for k, v in rates.items()},
        "seconds at 4.75 CPU",
        round(4.75 / report["rate"], 3),
        flush=True,
    )
    return report


def get_rate(tc, force=False):
    path = probe_path(tc)
    if path.is_file() and not force:
        d = json.loads(path.read_text())
        if (
            d["toolchain"] == tc.metadata()
            and d["host"] == platform.node()
            and d["processor"] == platform.machine()
            and d["binary_hashes"] == {k: sha(p) for k, p in make_probes(tc).items()}
        ):
            return d["rate"]
    return calibrate(tc)["rate"]


def load_envelope():
    """CPU shares observed at a 4.92 s wall guard, not tied to any input number."""
    rows = []
    with (RESEARCH / "results/official_results.csv").open() as f:
        for r in csv.DictReader(f):
            if r["version"] not in {"v22", "v23", "v24", "v25_g20", "v25_g23", "v26b"}:
                continue
            # Censor reports that have reached the CPU limit. Allow for
            # the last ~1% of the guard typically unused by the search.
            t = int(r["time_ms"]) / 1000.0
            rows.append(1.0 if t >= 4.67 else min(1.0, t / (4.92 * 0.99)))
    if len(rows) != 150:
        raise ValueError("Missing or duplicated load-calibration records")
    return sorted(rows)


def load_profile(style):
    if style == "idle":
        return [1.0]
    if style == "heavy":
        return [0.785]
    if style == "typical":
        return [statistics.median(load_envelope())]
    if style == "sample":
        return load_envelope()
    x = float(style)
    if not 0.1 <= x <= 1.0:
        raise ValueError("CPU share must be between .1 and 1")
    return [x]


def base_sample(text):
    """Use actual process work. Ignore time lost while this host's worker is descheduled."""
    d = dict(re.findall(r"(\w+)=(-?[.\d]+)", text))
    it, secs = ANCHOR["base"]
    cpu, wall = float(d["process_cpu"]), float(d["wall"])
    if cpu <= 0 or wall <= 0 or int(d["main_iters"]) <= 0:
        raise ValueError("Unusable local work sample " + text)
    rate = (float(d["main_iters"]) / cpu) / (it / secs)
    return rate, min(1.0, cpu / wall)


def batch_speed(binary, pool, workers, speed):
    """Measure one independent workload per worker, with all solver jobs stopped."""

    def sample(_):
        p = subprocess.run(
            [binary], input="", text=True, capture_output=True, timeout=25, env=clean_env(), check=True
        )
        return p.stdout.strip()

    records = list(pool.map(sample, range(workers)))
    rates, shares = zip(*(base_sample(t) for t in records))
    # Maintain a custom workload reference, if available, while tracking
    # variation in the host's speed with the same repeated v11 reference.
    multiplier = speed["rate"] / speed["by_probe"]["base"]
    rate = statistics.median(rates) * multiplier
    if not 0.1 <= rate <= 30:
        raise RuntimeError("Invalid measured work rate " + str(rate))
    return dict(
        workers=workers,
        raw=records,
        multiplier=multiplier,
        rate=rate,
        min_rate=min(rates) * multiplier,
        max_rate=max(rates) * multiplier,
        host_share=statistics.median(shares),
    )


def checked_rates(plan):
    """Derive all recorded block speeds again from the CPU probes in the plan."""
    schedules = {}
    if not plan.get("blocks"):
        return {s["id"]: plan["rate"] for s in plan["sources"]}
    scale = plan["speed"]["rate"] / plan["speed"]["by_probe"]["base"]
    for block in plan["blocks"]:
        measured = statistics.median(base_sample(s)[0] for s in block["raw"]) * scale
        if measured != block["rate"] or len(block["raw"]) != block["workers"]:
            raise ValueError("Inconsistent calibration block")
        for f in block["cases"]:
            if f in schedules:
                raise ValueError("Duplicated case in clock records")
            schedules[f] = measured
    if set(schedules) != {s["id"] for s in plan["sources"]}:
        raise ValueError("Clock records do not cover all cases")
    return schedules
