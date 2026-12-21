"""Assemble each treatment as its own hashed source for the paired simulator."""

import argparse
import collections as co
import csv
import json
import math
import os
import re
import statistics as st
import sys
from pathlib import Path

import builder

sys.path.insert(0, str(Path("../../tools").resolve()))
from cfbench import HERE, OUT, RESEARCH, sha, write_json
from cfbench.build import Toolchain, clock_variant
from cfbench.checks import verify_inputs
from cfbench.effects import detail, read_panel
from cfbench.families import generate, load_config
from cfbench.runner import run, verify


def variant(name, options):
    env = re.compile(r'at(?:oi|of)\(envs\("([A-Z0-9_]+)","([0-9e.E+\-]+)"\)\)')
    used = set()

    def value(m):
        k = m[1]
        if k.startswith("ROUTE_"):
            return m[0]
        used.add(k)
        v = options.get(k, m[2])
        if not re.fullmatch(r"[0-9e.E+\-]+", v) or not math.isfinite(float(v)):
            raise ValueError((k, v))
        return "(" + v + ")"

    builder.make(name)
    raw = env.sub(value, builder.s)
    if set(options) - used:
        raise ValueError((name, set(options) - used))
    assert "ROUTE_RNG" in raw and "ROUTE_TL" in raw
    clock_variant(raw)
    return raw


def arms(tag, names):
    folder = builder.base / "cfdev" / tag
    folder.mkdir(parents=True, exist_ok=True)
    output = []
    index = {}
    for label in names:
        k, *opts = label.split(":")
        if "=" in k:
            alias, name = k.split("=")
        else:
            alias = name = k
        if not all(re.fullmatch(r"[a-zA-Z0-9_]+", u) for u in (name, alias)) or alias in index:
            raise ValueError(k)
        option = dict(x.split("=") for x in opts)
        if len(option) != len(opts):
            raise ValueError(opts)
        code = variant(name, option)
        path = folder / (alias + ".cpp")
        if path.exists() and path.read_text() != code:
            raise ValueError("Changed source for " + alias)
        path.write_text(code)
        output.append(str(path.resolve()))
        index[alias] = dict(variant=name, options=option, sha=sha(path))
    write_json(folder / "definitions.json", index)
    return output


def run_trial(a):
    paths = arms(a.tag, a.variants)
    if a.dry:
        print(a.tag, *[Path(p).stem for p in paths])
        return
    tc = Toolchain(a.engine, a.std)
    if not a.inputs and not a.suite:
        selected = json.loads((RESEARCH / "results/cf_local/selection.json").read_text())
        assert selected["sha"] == sha(HERE / "profiles.json")
    inputs = OUT / "cases" / a.tag
    if a.inputs:
        inputs = a.inputs
    else:
        cfg = load_config(a.suite)
        generate(cfg, a.seed, a.siblings, inputs, a.workers)
        if cfg["engine"] == "physical":
            verify_inputs(tc, inputs, a.workers, False)
    lean = getattr(a, "current", False)
    versions = paths[:] if lean else ["v36", "v36b", *paths]
    if not lean and a.tag != "onset01":
        from identity36c import REFERENCE, verify_release
        verify_release()
        versions.insert(2, str(REFERENCE))
    if a.tag not in ("onset01", "structure01"):
        latest = Path("release/v36d.cpp").resolve()
        assert sha(latest) == json.loads(Path("v36d.lock.json").read_text())["sha256"]
        versions.insert(0 if lean else 3, str(latest))
    run(tc, versions, inputs, a.tag, "sim", a.workers, a.share, a.rate, "default", a.shuffle, None,
        baseline="v36d" if a.tag not in ("onset01", "structure01") else "v27b")
    verify(tc, a.tag, a.workers)
    detail([a.tag], a.baseline, output="cfstat/" + a.tag + "_paired")
    detail([a.tag], "v27b", output="cfstat/" + a.tag)
    if not lean and a.tag != "onset01":
        detail([a.tag], "v36c", output="cfstat/" + a.tag + "_vs36c")
    if a.tag not in ("onset01", "structure01") and a.baseline != "v36d":
        detail([a.tag], "v36d", output="cfstat/" + a.tag + "_vs36d")
    analyze(a.tag)


def meta(tag, row):
    folder = OUT / "runs" / tag
    p = folder / (row["file"] + "_" + row["arm"] + ".err")
    assert row["log_sha"] == sha(p)
    vals = {}
    for line in p.read_text().splitlines():
        arr = line.split()
        if arr and arr[0] in (
            "LOOP",
            "NET",
            "SCAN",
            "PHASE",
            "RING",
            "INDEX",
            "PICK",
            "FRAME",
            "TRIGGER",
        ):
            vals[arr[0]] = list(map(float, arr[1:]))
    return vals


def analyze(tag):
    plan, rows = read_panel(tag)
    results = co.defaultdict(list)
    for r in rows:
        if r["arm"] in ("v20", "v27b", "v36", "v36b", "v36c", "v36d"):
            continue
        m = meta(tag, r)
        i, accepted, root, chains, hit, t = m.get("LOOP", (0, 0, 0, 0, 0, 1))
        q = m.get("NET", [0] * 8)
        z = m.get("SCAN", [0] * 5)
        net = 25 * (q[-2] - q[-3])
        beam = 25 * (z[-1] - z[-2])
        a, b, f, pos, pct, before, end, frac = m.get("PHASE", [0] * 8)
        if pct:
            assert (
                0.62799 <= pct <= 0.92801 and frac >= 0.55999 and abs(end - before * pct / 0.788) < 0.0001
            )
        results[r["arm"]].append(
            dict(
                arm=r["arm"],
                file=r["file"],
                profile=r["profile"],
                points=float(r["points"]),
                status=r["status"],
                pre=float(r["points"]) * 25 - beam - net,
                net=net,
                beam=beam,
                Miters=i / 1.0e6,
                Mrate=i / max(1e-6, t) / 1.0e6,
                chains=chains / 1.0e3,
                hit=hit / 1.0e3,
                success=hit / max(1, chains),
                calls=z[0],
                samples=q[0],
                act=a,
                ok=b,
                level=f,
                pos=pos,
                cutoff=pct,
                trigger=m.get("TRIGGER", [0.469])[0],
            )
        )
    results = {a: v for a, v in results.items() if any(r["Miters"] for r in v)}
    Path("cfstat").mkdir(exist_ok=True)
    items = sum(results.values(), [])
    if not items:
        return
    with open("cfstat/" + tag + "_stages.csv", "w", newline="") as dest:
        w = csv.DictWriter(dest, list(items[0]))
        w.writeheader()
        w.writerows(items)
    cols = "pre net beam Miters Mrate chains hit success calls samples cutoff trigger".split()
    print("contributions per 25, mean work for nontrivial inputs", " ".join(cols))
    for arm, cases in sorted(results.items()):
        print(
            arm,
            *[
                round(st.fmean(r[k] for r in cases if k in ("pre", "net", "beam") or r["Miters"] > 0), 4)
                for k in cols
            ],
        )


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("tag")
    ap.add_argument("seed", type=int)
    ap.add_argument("shuffle", type=int)
    ap.add_argument("variants", nargs="+")
    ap.add_argument("--engine", default="native")
    ap.add_argument("--std", default="20")
    ap.add_argument("--inputs", type=Path)
    ap.add_argument("--suite")
    ap.add_argument("--baseline", help="reference for paired changes, normally v36d")
    ap.add_argument("--siblings", type=int, default=4)
    ap.add_argument("--share", default="sample")
    ap.add_argument("--rate", type=float)
    ap.add_argument("--workers", type=int, default=int(os.getenv("WORKERS", "4")))
    ap.add_argument("--current", action="store_true", help="v36d with v27b and v20 as secondary controls")
    ap.add_argument("--dry", action="store_true")
    args = ap.parse_args()
    if args.baseline is None:
        args.baseline = "counter" if args.tag in ("onset01", "structure01") else "v36d"
    run_trial(args)
