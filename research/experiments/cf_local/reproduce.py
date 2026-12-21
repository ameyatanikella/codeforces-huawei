"""Portable evidence check. Run after extracting into a separate, empty directory."""

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import OUT, ROOT, RESEARCH, sha, worker_count
from cfbench import effects, runner
from cfbench.build import Toolchain
from cfbench.families import generate


def check_files(book):
    for name, digest in book["files"].items():
        p = ROOT / name
        if not p.is_file() or sha(p) != digest:
            raise ValueError("Missing or altered evidence " + name)
    print("Verified", len(book["files"]), "files against their content digests.", flush=True)


def find_inputs(folder, meta, jobs):
    if folder == "public":
        return RESEARCH / "tests/ex"
    if folder == "shh":
        return RESEARCH / "experiments/research_v20/bench_shadow_holdout"
    if folder.startswith("original/"):
        return ROOT / folder[9:]
    p = OUT / "cases" / folder
    cfg = meta["manifests"][folder]
    manifest = ROOT / cfg
    config = json.loads(manifest.read_text())
    generate(config["config"], config["seed"], config["siblings"], p, jobs)
    generated = json.loads((p / "manifest.json").read_text())
    if generated != config:
        raise ValueError("Regeneration differs for " + folder)
    return p


def verify(book, idx, jobs, full=False):
    check_files(book)
    if not idx and not full:
        return
    reports = {d["tag"]: d for d in book["runs"]}
    wanted = list(reports) if full else idx
    for arg in wanted:
        if arg not in reports:
            raise ValueError("Unknown run " + arg)
    tc = Toolchain("native", "20")
    cache = {}
    n = 0
    for name in wanted:
        spec = reports[name]
        key = spec["input"]
        if key not in cache:
            cache[key] = find_inputs(key, book, jobs)
        try:
            effects.OUT = runner.OUT = ROOT / spec["root"]
            tag = spec["name"]
            plan, rows = effects.read_panel(tag)
            for a in plan["arms"]:
                if a["source_sha"] != sha(ROOT / spec["sources"][a["name"]]):
                    raise ValueError(a["name"])
            runner.verify(tc, tag, jobs, cache[key])
            n += len(rows)
        finally:
            effects.OUT = runner.OUT = OUT
    print("Verified", n, "attempts, including any zero scores.", flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("inventory", type=Path)
    ap.add_argument("tags", nargs="*")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("-j", "--workers", type=int, default=3)
    opts = ap.parse_args()
    book = json.loads(opts.inventory.read_text())
    if opts.list:
        for r in book["runs"]:
            print(r["tag"], r["input"], r["attempts"])
    else:
        verify(book, opts.tags, worker_count(opts.workers), opts.all)


if __name__ == "__main__":
    main()
