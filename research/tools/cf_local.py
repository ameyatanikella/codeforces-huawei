#!/usr/bin/env python3
"""Calibrated local judge and generator for Codeforces 2291A."""

import argparse
from decimal import InvalidOperation
import json
import os
import re
import sys
from pathlib import Path

from cfbench import OUT
from cfbench.reference import common_reference, with_reference
from cfbench.build import ARCHES, Toolchain, build_arm
from cfbench.calibration import calibrate
from cfbench.checks import verify_inputs
from cfbench.families import generate, load_config
from cfbench.runner import run, score, stats, verify


def main():
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="op", required=True)

    def branch(label, description, engine=True, workers=True):
        q = sub.add_parser(label, help=description)
        if engine:
            q.add_argument(
                "--engine",
                choices=ARCHES,
                default="native",
                help="native or x64 host build, GNU, or original project flags",
            )
            q.add_argument("--std", choices=["20", "23"], default="20")
        if workers:
            q.add_argument(
                "-j", "--workers", type=int, help="parallel cases, at most half the physical cores"
            )
        return q

    def models(q):
        q.add_argument("versions", nargs="+", help="solver names in versions/ or paths to .cpp files")
        q.add_argument(
            "--mode",
            choices=["sim", "release", "screen"],
            default="sim",
            help="simulated clock, actual defaults, or explicit reduced wall budget",
        )

    def suite(q):
        q.add_argument("--suite", default=None, help="locked local model, a JSON config, or legacy")
        q.add_argument(
            "--seed", type=int, default=None, help="generator seed. A fresh seed is printed if omitted."
        )
        q.add_argument(
            "--siblings", type=int, choices=[1, 4], default=1, help="1 for 25 cases or 4 for 100"
        )

    q = branch("build", "compile solvers and the unmodified official scorer", workers=False)
    models(q)
    q = branch("probe", "measure work per CPU second on this machine", workers=False)
    q.add_argument("--reps", type=int, default=3)
    q.add_argument(
        "--reference", type=Path, help="Optional file of CF36timing lines from the same compiler setting"
    )
    q = branch("generate", "create a reproducible 25- or 100-case suite", engine=False)
    q.add_argument("directory", type=Path)
    suite(q)
    q = branch("check", "check generated cases against the official scorer")
    q.add_argument("directory", type=Path)
    q.add_argument("--deep", action="store_true", help="validate every input field")
    q = branch("score", "score one order on one input", workers=False)
    q.add_argument("instance", type=Path)
    q.add_argument("order", type=Path)
    q = branch("run", "generate or use existing inputs and compare solver builds")
    models(q)
    suite(q)
    q.add_argument("--baseline", help="reference for point differences, default v36d")
    q.add_argument("--tag", required=True, help="unique run name under bin/cf_local/runs")
    q.add_argument("--inputs", type=Path, help="existing folder with .in files or one instance")
    q.add_argument("--solver-seed", type=int, help="use the default solver seed when omitted")
    q.add_argument("--shuffle", type=int, default=87331)
    q.add_argument(
        "--share", default="sample", help="sample, idle, typical, heavy or a CPU share in (0,1]"
    )
    q.add_argument(
        "--block-cases",
        type=int,
        help="recheck speed with a matched load every K cases, zero for a fixed calibration",
    )
    q.add_argument("--rate", type=float, help="override measured ratio for sensitivity checks")
    q.add_argument("--seconds", type=float, help="only screen mode uses ROUTE_TL")
    q.add_argument("--no-control", action="store_true", help="skip the automatic v20 and v27b arms")
    q = branch("verify", "independently rescore all saved orders")
    q.add_argument("tag")
    q.add_argument("--inputs", type=Path)
    q = branch(
        "report",
        "show Codeforces-style results and optional historical errors",
        engine=False,
        workers=False,
    )
    q.add_argument("tag")
    q.add_argument("arm")
    q.add_argument("--panel", type=int, help="one 1-based sibling panel, default all")
    q.add_argument("--history", help="recorded release name or a 25-line Codeforces results file")
    q = branch("summary", "report a saved run", engine=False, workers=False)
    q.add_argument("tag")
    q.add_argument("--baseline", help="default v36d, falling back to v27b on older panels")
    q = branch(
        "compare", "decompose paired point changes across independent panels", engine=False, workers=False
    )
    q.add_argument("tags", nargs="+")
    q.add_argument("--baseline", help="default v36d, falling back to v27b on older panels")
    q.add_argument("--arms", nargs="+", help="one or more candidates, default all arms in the first run")
    q.add_argument("--output", type=Path, help="prefix for a JSON report and per-case CSV")
    a = p.parse_args()
    if a.op == "report":
        from cfbench.report import render

        print(render(a.tag, a.arm, a.panel, a.history))
        return
    if a.op == "compare":
        from cfbench.effects import detail, read_panel

        groups = [{v["name"] for v in read_panel(tag)[0]["arms"]} for tag in a.tags]
        detail(a.tags, common_reference(groups, a.baseline), a.arms, a.output)
        return
    if a.op == "summary":
        from cfbench.effects import read_panel

        plan, rows = read_panel(a.tag)
        ref = common_reference([[v["name"] for v in plan["arms"]]], a.baseline)
        print("Reference", ref)
        stats(rows, ref)
        return
    if a.op == "run":
        a.versions, a.baseline = with_reference(a.versions, a.baseline)
        print("Reference", a.baseline, flush=True)
    if a.op in ("generate", "run") and not getattr(a, "inputs", None):
        if a.op == "run" and not re.fullmatch("[a-zA-Z0-9_+-]+", a.tag):
            raise ValueError("Use a simple run name")
        seed = a.seed if a.seed is not None else int.from_bytes(os.urandom(8), "big")
        print("Input seed", seed, flush=True)
        path = a.directory if a.op == "generate" else OUT / "cases" / a.tag
        inputs = generate(load_config(a.suite), seed, a.siblings, path, a.workers)
        if a.op == "generate":
            return
        a.inputs = inputs
    tc = Toolchain(a.engine, a.std)
    if a.op == "probe":
        calibrate(tc, a.reps, a.reference)
    elif a.op == "build":
        print(json.dumps(tc.metadata()))
        for v in a.versions:
            print(json.dumps(build_arm(tc, v, a.mode)))
        print("scorer", tc.scorer())
    elif a.op == "check":
        verify_inputs(tc, a.directory, a.workers, a.deep)
    elif a.op == "score":
        fields, record = score(tc.scorer(), a.instance, a.order)
        print(record, end="")
        if fields["valid"] != "yes":
            sys.exit(1)
    elif a.op == "run":
        rows = run(
            tc,
            a.versions,
            a.inputs,
            a.tag,
            a.mode,
            a.workers,
            a.share,
            a.rate,
            a.solver_seed if a.solver_seed is not None else "default",
            a.shuffle,
            a.seconds,
            baseline=a.baseline,
            block_cases=a.block_cases,
            control=not a.no_control,
        )
        print(OUT / "runs" / a.tag / "scores.csv")
        if any(x["status"] != "OK" for x in rows):
            sys.exit(1)
    elif a.op == "verify":
        verify(tc, a.tag, a.workers, a.inputs)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError, RuntimeError, InvalidOperation) as exc:
        sys.exit(f"cf_local: {exc}")
