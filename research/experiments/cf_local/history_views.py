"""Derive the archived-v20 columns for historical analysis. Raw runs are immutable."""

import csv
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import OUT, sha, write_json
from cfbench.effects import read_panel

ARCHIVED = "af8889747219fcb7af0f5c7c0c4b2e6a552d979fcaccf4e8fd6fd1aa17acb2ca"
CONTROL = "dd0817e911cbde11a5d22b4128b6409b4ebb57b1c42edb8cc129f20ae88495fa"
VIEWS = OUT / "historical"
REPEAT = {"mix01": "archive01", "mix02": "archive02"}


def make(tag):
    plan, raw = read_panel(tag)
    recheck = REPEAT.get(tag, tag)
    extra, records = read_panel(recheck)
    for key in ("mode", "seed", "share", "shuffle", "toolchain", "scorer", "quantum"):
        assert plan[key] == extra[key]
    meta = {r["name"]: r for r in extra["arms"]}
    assert meta["v20cf"]["source_sha"] == ARCHIVED
    assert meta["v20"]["source_sha"] == CONTROL
    assert next(a for a in plan["arms"] if a["name"] == "v20")["source_sha"] == CONTROL
    index = {r["file"]: r for r in records if r["arm"] == "v20cf"}
    assert set(index) == {d["id"] for d in plan["sources"]}
    out = []
    for r in raw:
        if r["arm"] == "v20cf":
            continue
        if r["arm"] == "v20":
            c = index[r["file"]]
            assert all(
                c[k] == r[k]
                for k in ("profile", "sibling", "input_sha", "share", "seed", "mode", "standard")
            )
            r = dict(c, arm="v20")
        out.append(r)
    directory = VIEWS / "runs" / tag
    directory.mkdir(parents=True, exist_ok=True)
    # A statistical view has no physical clock block of its own. Only the raw runs
    # record the actual order, binaries and rates. Verify the raw runs separately.
    folder = Path(plan["inputs"]).name
    path = VIEWS / "cases" / folder
    path.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(OUT / "cases" / folder / "manifest.json", path / "manifest.json")
    proof = {name: sha(OUT / "runs" / name / "checksums.json") for name in sorted({tag, recheck})}
    view = dict(
        format="statistical-view",
        inputs=str(path),
        shuffle=plan["shuffle"],
        seed=plan["seed"],
        sources=plan["sources"],
        v20cf_alias="v20",
        historical_source=ARCHIVED,
        raw=proof,
        schedule=[[r["file"], r["arm"], float(r["share"])] for r in out],
    )
    write_json(directory / "plan.json", view)
    with (directory / "scores.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, list(out[0]))
        w.writeheader()
        w.writerows(out)
    write_json(directory / "checksums.json", {k: sha(directory / k) for k in ("plan.json", "scores.csv")})
    print(tag, "v20cf as historical v20", recheck, len(index), "matched rows")


if __name__ == "__main__":
    for tag in sys.argv[1:]:
        make(tag)
