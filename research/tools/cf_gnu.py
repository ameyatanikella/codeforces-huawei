#!/usr/bin/env python3
"""Run the same routing cases on pinned Linux x86-64 GCC 13.2 and 14.2 builds."""

import argparse
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

from cfbench import CF, OUT, ROOT, effects, runner, worker_count, write_json
from cfbench.build import Toolchain, source
from cfbench.checks import verify_inputs
from cfbench.families import generate, load_config
from cfbench.report import render
from cfbench.reference import common_reference, with_reference

sys.path.insert(0, str(CF))
from prepare_linux import prepare


def linux(standard, *args, inputs=None, check=True):
    env = dict(os.environ, CF_LOCAL_DIR=str(OUT))
    env.pop("INPUTS", None)
    if inputs is not None:
        env["INPUTS"] = str(inputs)
    return subprocess.run(
        ["bash", str(CF / "linux.sh"), str(standard), *map(str, args)], env=env, check=check
    ).returncode


def copy_cases(inputs, target):
    # Bind only the requested inputs and a manifest, never the surrounding directory.
    sources = runner.collect(inputs)
    target.mkdir(parents=True, exist_ok=False)
    for s in sources:
        shutil.copyfile(s["path"], target / s["path"].name)
    if (inputs / "manifest.json").exists():
        shutil.copyfile(inputs / "manifest.json", target / "manifest.json")
    if [s["sha"] for s in runner.collect(target)] != [s["sha"] for s in sources]:
        raise ValueError("File changed while staging")


def report(tag, standards, folder, baseline, workers):
    group = OUT / "reports" / tag
    tc = Toolchain("native", "20")
    scores = {}
    failures = 0
    expected = None
    current = {}
    try:
        for standard in standards:
            effects.OUT = runner.OUT = OUT / ("gnu" + standard)
            plan, rows = effects.read_panel(tag)
            settings = plan["toolchain"]
            version = "13.2.0" if standard == "20" else "14.2.0"
            if (
                settings["standard"] != standard
                or version not in settings["compiler"]
                or settings["arch"] != "x86_64"
                or settings["os"] != "Linux"
                or "-static" not in settings["flags"]
            ):
                raise ValueError(f"Compiler mismatch in {standard}")
            staged = {a["name"]: a["source_sha"] for a in plan["arms"]}
            baseline = common_reference([staged], baseline)
            signature = (plan["schedule"], plan["mode"], plan["seed"], staged)
            if expected is not None and signature != expected:
                raise ValueError("Source, inputs, clock shares or launch orders differ")
            expected = signature
            print("Rescoring", settings["compiler"], "on this host", flush=True)
            runner.verify(tc, tag, workers, folder)
            estimates = effects.detail([tag], baseline, output=group / ("gcc" + standard))
            for arm in staged:
                (group / f"gcc{standard}-{arm}.txt").write_text(render(tag, arm) + "\n")
            scores[standard] = {e["arm"]: e for e in estimates}
            current[standard] = {(r["file"], r["arm"]): r for r in rows}
            failures += sum(r["status"] != "OK" for r in rows)
    finally:
        effects.OUT = runner.OUT = OUT
    combined = []
    if len(standards) == 2:
        print("Matched panel results per 25")
        print("arm     G++20    G++23    average    mean delta     same orders")
        for a, e in scores["20"].items():
            x = e["per25"]
            y = scores["23"][a]["per25"]
            matches = [
                rec["sha256"] == current["23"][k]["sha256"]
                and rec["status"] == current["23"][k]["status"] == "OK"
                for k, rec in current["20"].items()
                if k[1] == a
            ]
            m = (x["points"] + y["points"]) / 2
            d = (x["delta"] + y["delta"]) / 2
            print(
                f"{a:7} {x['points']:8.4f} {y['points']:8.4f} {m:9.4f} {d:+11.4f}        {sum(matches)}/{len(matches)}"
            )
            combined.append(dict(arm=a, mean=m, mean_delta=d, n=len(matches), same_order=sum(matches)))
    write_json(
        group / "summary.json",
        dict(tag=tag, baseline=baseline, failures=failures, combined=combined, by_standard=scores),
    )
    print("Report", group / "summary.json")
    return int(failures > 0)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument(
        "versions", nargs="*", help="Compare to v36d, with v20 and v27b secondary controls. Default candidate v37."
    )
    p.add_argument("--tag", help="unique run tag")
    p.add_argument("--std", choices=["20", "23", "both"], default="both")
    p.add_argument("--mode", choices=["sim", "release"], default="sim")
    p.add_argument("--inputs", type=Path, help="an .in file or a directory")
    p.add_argument("--suite", help="use another family JSON file or legacy")
    p.add_argument("--siblings", type=int, choices=[1, 4], default=1)
    p.add_argument("--seed", type=int)
    p.add_argument("--shuffle", type=int, default=87331)
    p.add_argument("--workers", "-j", type=int, default=2)
    p.add_argument("--baseline", help="reference for point differences, default v36d")
    p.add_argument("--pull", action="store_true", help="fetch the pinned compiler images and exit")
    p.add_argument("--report", action="store_true", help="rescore an existing pair without Docker")
    a = p.parse_args()
    standards = ["20", "23"] if a.std == "both" else [a.std]
    if a.pull:
        for standard in standards:
            linux(standard, "pull")
        return 0
    if not a.tag or not re.fullmatch("[a-zA-Z0-9_+-]+", a.tag):
        p.error("Supply --tag with a simple run name")
    n = worker_count(a.workers)
    folder = OUT / "cases" / a.tag
    if a.report:
        return report(a.tag, standards, a.inputs or folder, a.baseline, n)
    versions, a.baseline = with_reference(a.versions or ["v37"], a.baseline)
    print("Reference", a.baseline, flush=True)
    portable = [str(source(v).relative_to(ROOT)) if v.endswith(".cpp") else v for v in versions]
    if a.inputs and (a.suite or a.seed is not None or a.siblings != 1):
        p.error("Choose existing inputs or generator options")
    for standard in standards:
        if (OUT / ("gnu" + standard) / "runs" / a.tag).exists():
            raise FileExistsError("Choose a new name for this run")
    prepare(versions)
    for standard in standards:
        linux(standard, "info")
    if a.inputs:
        copy_cases(a.inputs, folder)
    else:
        seed = a.seed if a.seed is not None else int.from_bytes(os.urandom(8), "big")
        print("Generator seed", seed, flush=True)
        cfg = load_config(a.suite)
        generate(cfg, seed, a.siblings, folder, n)
        if cfg["engine"] == "physical":
            verify_inputs(Toolchain("native", "20"), folder, n)
    for standard in standards:
        rc = linux(
            standard,
            "run",
            *portable,
            "--baseline",
            a.baseline,
            "--mode",
            a.mode,
            "--inputs",
            "/cases",
            "--tag",
            a.tag,
            "--workers",
            n,
            "--shuffle",
            a.shuffle,
            inputs=folder,
            check=False,
        )
        if rc and not (OUT / ("gnu" + standard) / "runs" / a.tag / "checksums.json").exists():
            raise RuntimeError("Execution interrupted on G++" + standard)
        linux(standard, "verify", a.tag, "--workers", n, inputs=folder)
    return report(a.tag, standards, folder, a.baseline, n)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, subprocess.CalledProcessError, RuntimeError) as e:
        sys.exit("cf_gnu: " + str(e))
