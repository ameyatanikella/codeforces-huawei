"""Independent structural checks for generated tests and saved starting orders."""

import concurrent.futures
import json
import re
from pathlib import Path

from . import sha, worker_count
from .runner import collect, score


def check_input(path):
    # Fixed-point lexical rules. A generated test must be a valid instance
    # before it can be used to measure a solver.
    raw = path.read_bytes()
    rows = raw.split()
    tokens = iter(rows)

    def nat(lo, hi):
        x = next(tokens)
        if not x.isdigit() or not lo <= int(x) <= hi:
            raise ValueError((path, x, lo, hi))
        return int(x)

    def real(hi):
        x = next(tokens)
        if not re.fullmatch(rb"[0-9]{1,3}(?:\.[0-9]{1,3})?", x) or not 0 <= float(x) <= hi:
            raise ValueError((path, x, hi))

    n = nat(1, 500)
    nat(1, 200000)
    nat(1, 10**15)
    for _ in range(n):
        real(100)
        nat(0, 50000)
        nat(1, 10000)
        nat(1, 10000)
    for maximum in [100, 1]:
        for i in range(n):
            for j in range(n):
                real(maximum if i != j else 0)
    m = nat(0, 5000)
    links = {(nat(1, n), nat(1, n)) for _ in range(m)}
    if len(links) != m or any(a == b for a, b in links):
        raise ValueError("Bad precedence list")
    for _ in range(n):
        left = nat(1, n)
        nat(left, n)
    if next(tokens, None) is not None:
        raise ValueError("Trailing input token")
    return n


def _one(job):
    scorer, source, d, deep = job
    p = source["path"]
    if deep and check_input(p) != d["n"]:
        raise ValueError("wrong n")
    out = p.parent / "witness" / (p.stem + ".out")
    if sha(out) != d["witness_sha"]:
        raise ValueError("witness hash mismatch")
    fields, _ = score(scorer, p, out)
    if fields["valid"] != "yes" or fields["cost"] != f"{d['anchors']} / {d['budget']}":
        raise ValueError((p, fields))
    return 1


def verify_inputs(tc, directory, workers=None, deep=False):
    manifest = json.loads((Path(directory) / "manifest.json").read_text())
    cases = {d["id"]: d for d in manifest["cases"]}
    if manifest["engine"] != "physical":
        raise ValueError("Witnesses are only recorded by the rebuilt generator")
    sources = collect(directory)
    if len({x["seed"] for x in cases.values()}) != len(cases):
        raise ValueError("Seed collision")
    for p in manifest["config"]["profiles"]:
        batch = [t for t in cases.values() if t["profile"] == p["profile"]]
        if len(batch) != manifest["siblings"] or any(
            t["n"] != p["n"] or t["family"] != p["family"] for t in batch
        ):
            raise ValueError("Sibling mismatch")
    binary = tc.scorer()
    jobs = [(binary, x, cases[x["id"]], deep) for x in sources]
    with concurrent.futures.ProcessPoolExecutor(worker_count(workers)) as pool:
        count = sum(pool.map(_one, jobs))
    print(
        "Validated",
        count,
        "feasible witnesses with the official scorer"
        + (" and checked every input field" if deep else ""),
    )
