"""Repeat the family selections with the validation scores physically removed."""

import argparse
import csv
import io
import json
import shutil
import sys
import tempfile
from contextlib import redirect_stdout
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import CF, OUT, RESEARCH, effects, sha, write_json
import assign
import catalog
import decision
import fit
import history_views

HISTORY = catalog.HISTORY
DEV = catalog.RESEARCH_DIR / "v36"
FIT = (
    set(catalog.TRAIN) | set(catalog.ALIASES) | {"v13", "v13_repeat", "v15", "v16", "v25_g20", "v25_g23"}
)


def copy_rows(src, target, field, allowed):
    target.parent.mkdir(parents=True, exist_ok=True)
    kept = 0
    with src.open() as f, target.open("w", newline="") as g:
        reader = csv.DictReader(f)
        writer = csv.DictWriter(g, reader.fieldnames)
        writer.writeheader()
        for r in reader:
            if r[field] in allowed:
                kept += 1
                writer.writerow(r)
    if kept == 0:
        raise ValueError(f"no permitted records available in {src}")


def restrict_panel(temp, tag, allowed):
    orig = OUT / "runs" / tag
    copy = temp / "runs" / tag
    history_views.make(tag)
    current = effects.OUT
    effects.OUT = history_views.VIEWS
    plan, _ = effects.read_panel(tag)
    effects.OUT = current
    orig = history_views.VIEWS / "runs" / tag
    folder = Path(plan["inputs"]).name
    path = temp / "cases" / folder
    path.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(OUT / "cases" / folder / "manifest.json", path / "manifest.json")
    plan["inputs"] = str(path)
    plan["schedule"] = [r for r in plan["schedule"] if r[1] in allowed]
    write_json(copy / "plan.json", plan)
    copy_rows(orig / "scores.csv", copy / "scores.csv", "arm", allowed)
    write_json(copy / "checksums.json", {k: sha(copy / k) for k in ("scores.csv", "plan.json")})


def reproduce_selection(temp):
    path = temp / "selection.csv"
    copy_rows(HISTORY, path, "version", decision.ARMS)
    catalog.HISTORY = path
    for tag in ("reviewlock", "reviewprior", "reviewlegacy"):
        restrict_panel(temp, tag, decision.ARMS)
    effects.OUT = temp
    result, _ = decision.analyze(*decision.data())
    result["sha"] = sha(CF / ("families_" + result["choose"] + ".json"))
    assert result == json.loads((RESEARCH / "results/cf_local/selection.json").read_text())
    print("unchanged selection and bootstrap", result["choose"], result["sha"])


def same(path):
    assert sha(path) == sha(CF / path.name), path
    print("unchanged", path.stem, sha(path))


def replay(args):
    with tempfile.TemporaryDirectory() as tmp:
        temp = Path(tmp)
        history = temp / "train.csv"
        copy_rows(HISTORY, history, "version", FIT)
        fit.HISTORY = catalog.HISTORY = history
        for tag in ("graphcheck1", "graphcheck2", "guardfresh", "vault1"):
            copy_rows(DEV / (tag + ".csv"), temp / "v36" / (tag + ".csv"), "arm", {"v20"})
        catalog.RESEARCH_DIR = temp
        cfg = temp / "families_first.json"
        write_json(cfg, catalog.initial())
        same(cfg)
        assert sha(cfg) == "e7583ba7c41b5420fce11e6ce0feb87c03bf13ca1c6228a0f439374a03eb105c"
        if args.first:
            return
        fit.OUT = catalog.OUT = temp
        stages = [
            ("second", ["mix01", "mix02"], 4, 0.85, None),
            ("finalist", ["mix03"], 1, 0.85, "repeat03"),
            ("lock", ["tune04"], 1, 0.61, None),
        ]
        if args.alternative:
            stages.append(("prior", ["refine"], 1, 0.61, None))
        for stage, tags, count, step, rep in stages:
            for tag in tags + ([rep] if rep else []):
                restrict_panel(temp, tag, catalog.TRAIN)
            cfg = temp / ("families_" + stage + ".json")
            with redirect_stdout(io.StringIO()):
                fit.fit(tags, count, step, True, rep, cfg)
            same(cfg)
            if args.second:
                return
            if stage == "lock":
                assigned = temp / "families_assigned.json"
                write_json(assigned, assign.choose()[0])
                same(assigned)
        if args.alternative:
            reproduce_selection(temp)


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    group = ap.add_mutually_exclusive_group()
    for name in ("first", "second", "alternative"):
        group.add_argument("--" + name, action="store_true")
    replay(ap.parse_args())
