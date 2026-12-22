"""Archive sources, calibration plans, released attempts and independently checkable outputs.

The evidence from development can be packed by pass name or by reading a small
explicit list of tags. No local binaries or user account files are included.
"""

import argparse, hashlib, json, os, sys, zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import ROOT, OUT, CF, HERE, RESEARCH, sha
from cfbench import effects
from cfbench.build import source

TRAIN = "mix01 mix02 archive01 archive02 mix03 repeat03 tune04 refine".split()
EVAL = "reviewlock reviewprior reviewlegacy".split() + [
    f"audit{kind}{i}" for i in (1, 2) for kind in ("legacy", "oldlaw", "updated", "prior")
]
TEST = "smoke20 smoke20tracked legacyTest smokenative23 smokex6420 smokex6423".split()
PRIOR = [
    "v4",
    "v6",
    "v10",
    "v14",
    "v17",
    "v17d",
    "v17q",
    "v20",
    "v20cf",
    "v21",
    "v22",
    "v23",
    "v24",
    "v26b",
    "v27b",
    "v36",
    "v36b",
]
HOLD = RESEARCH / "experiments/research_v20/bench_shadow_holdout"
STUDY = CF.parent / "v36"


def rel(p):
    p = Path(p).resolve()
    return p.relative_to(ROOT).as_posix()


class Bundle:
    def __init__(self, out):
        self.z = out
        self.book = dict(version=1, files={}, manifests={}, runs=[])

    def add(self, p, dest=None, digest=None):
        name = dest or rel(p)
        if name in self.book["files"]:
            if digest and digest != self.book["files"][name]:
                raise ValueError("Multiple incompatible files " + name)
            return name
        b = Path(p).read_bytes()
        q = hashlib.sha256(b).hexdigest()
        if digest and q != digest:
            raise ValueError("Source differs from launch " + name)
        self.book["files"][name] = q
        self.z.writestr(name, b)
        return name

    def folder(self, folder, patterns, deep=False):
        for pattern in patterns:
            for p in sorted(folder.rglob(pattern) if deep else folder.glob(pattern)):
                if p.is_file() and not p.name.startswith(".") and "__pycache__" not in p.parts:
                    self.add(p)

    def core(self):
        for name in PRIOR:
            self.add(source(name))
        self.add(ROOT / "scorer/local_scorer.cpp")
        self.folder(RESEARCH / "tests/ex", ["*.in", "*.out"])
        self.add(RESEARCH / "results/official_results.csv")
        self.folder(HERE, ["*.py", "*.json", "*.cpp", "*.hpp", "*.md"])
        for name in ("cf_local.py", "cf_gnu.py", "bench.py"):
            self.add(HERE.parent / name)
        self.folder(CF, ["*.py", "*.sh", "*.cpp", "*.md", "*.sha256", "*.csv", "*.json", "*.log"])
        self.folder(RESEARCH / "results/cf_local", ["*.csv", "*.md", "*.json"], True)
        for name in ("p1.csv", "p2.csv", "targets.json", "picks2.json"):
            self.add(CF.parent / "research_shadow" / name)
        for name in (
            "gen_param.py",
            "probe_v11_base.cpp",
            "probe_v11_o3.cpp",
            "probe_mem.cpp",
            "probe_mem_results.txt",
        ):
            self.add(CF.parent / "calib" / name)
        for tag in ("graphcheck1", "graphcheck2", "guardfresh", "vault1"):
            self.add(STUDY / (tag + ".csv"))
        self.add(STUDY / "low_power_check.sh")
        for root in (OUT, OUT / "gnu20", OUT / "gnu23"):
            self.folder(root / "build", ["speed.json"], True)
        if (OUT / "qa").is_dir():
            self.folder(OUT / "qa", ["*.json", "*.csv"], True)

    def solver(self):
        self.folder(STUDY / "release", ["v36*.cpp", "v36*.diff"])
        for v in ("v27b", "v36", "v36b", "v36c", "v36d"):
            for p in (ROOT / "versions/compact" / (v + ".cpp"), RESEARCH / "sources/former_names" / ("solver_" + v + ".cpp")):
                if p.exists():
                    self.add(p)
        self.add(CF.parent / "v27/shrink.py")
        self.folder(
            STUDY, ["*.py", "*.sh", "*.inc", "*.cpp", "*.md", "*.lock.json", "*.sha256", "*.txt", "*.log"]
        )
        self.folder(STUDY / "cfstat", ["*.json", "*.csv", "*.md", "*.seen"], True)
        self.folder(STUDY, ["posted36*.raw"])
        self.add(ROOT / "stats.md")
        for n in (
            "standard1",
            "checkpoint",
            "graphfull",
            "stagecheck1",
            "standard2",
            "checkhist",
            "tiny36c",
            "tiny36d",
            "eratrial",
            "dynamics1",
            "drift1",
            "vaultpost",
            "geometry80",
            "rankgain",
            "ranksanity",
            "bridgegain",
            "inspectgaps",
            "graphredo",
            "tinyc0",
        ):
            p = STUDY / (n + ".csv")
            if p.is_file():
                self.add(p)
        self.folder(RESEARCH / "results/scorecards", ["v36*.csv"])
        self.folder(RESEARCH / "results/analyses", ["v36*.md"])
        for version in ("v36c", "v36d"):
            self.folder(RESEARCH / "results" / version, ["*.csv", "*.md", "*.json"], True)
        self.folder(ROOT / "bin/v36_study/candidatec", ["*.cpp", "*.json"])
        self.folder(ROOT / "bin/v36_study/cfdev", ["definitions.json"], True)

    def run(self, tag, gnu="", folder=None):
        root = OUT / ("gnu" + gnu) if gnu else OUT
        spec = {
            "name": tag,
            "tag": ("gcc" + gnu + "-" if gnu else "") + tag,
            "root": rel(root),
            "sources": {},
        }
        try:
            effects.OUT = root
            plan, rows = effects.read_panel(tag)
        finally:
            effects.OUT = OUT
        here = root / "runs" / tag
        for name in ["checksums.json", "scores.csv", "plan.json"]:
            self.add(here / name)
        for arm in plan["arms"]:
            p = Path(arm["source"])
            if p.is_relative_to("/cf"):
                p = ROOT / p.relative_to("/cf")
            k=arm["name"]
            if not p.is_file():
                p = source(k)
            if k in ("v36c","v36d") and sha(p) != arm["source_sha"]:
                p = STUDY / "release" / (k+".cpp")
            spec["sources"][arm["name"]] = self.add(p, digest=arm["source_sha"])
        for row in rows:
            stem = row["file"] + "_" + row["arm"]
            for suffix, k in ((".err", "log_sha"), (".out", "sha256"), (".score", "score_sha")):
                self.add(here / (stem + suffix), digest=row.get(k))
        spec["attempts"] = len(rows)
        inputs = Path(folder or plan["inputs"]).resolve()
        if inputs == (RESEARCH / "tests/ex").resolve():
            key = "public"
        elif inputs == HOLD.resolve():
            self.folder(inputs, ["*.in"])
            key = "shh"
        elif (inputs / "manifest.json").is_file():
            key = inputs.name
            stored = "snapshots/" + key + "/manifest.json"
            self.add(inputs / "manifest.json", stored, digest=sha(inputs / "manifest.json"))
            self.book["manifests"][key] = stored
        else:
            key = "original/" + rel(inputs)
            self.folder(inputs, ["*.in"])
        spec["input"] = key
        self.book["runs"].append(spec)
        print(spec["tag"], len(rows), key, flush=True)

    def finish(self):
        self.z.writestr("inventory.json", json.dumps(self.book, indent=1, sort_keys=True) + "\n")


def main(a):
    target = Path(a.target).resolve()
    if target.exists():
        raise FileExistsError(target)
    stage = target.with_suffix(target.suffix + f".building{os.getpid()}")
    with zipfile.ZipFile(stage, "x", compression=zipfile.ZIP_DEFLATED, compresslevel=3) as arc:
        pack = Bundle(arc)
        pack.core()
        if a.solver:
            pack.solver()
        for name in a.tags or (TEST + TRAIN + EVAL if not a.solver else []):
            pack.run(name)
        for k in a.dual or ([] if a.solver else ["public=public", "compatibility=smoke"]):
            tag, key = k.split("=", 1)
            folder = (
                RESEARCH / "tests/ex"
                if key == "public"
                else HOLD
                if key == "shh"
                else OUT / "cases" / key
            )
            for std in ("20", "23"):
                pack.run(tag, std, folder)
            pack.folder(OUT / "reports" / tag, ["*.csv", "*.json", "*.txt"], True)
        pack.finish()
    with zipfile.ZipFile(stage) as z:
        book = json.loads(z.read("inventory.json"))
        assert len(z.infolist()) == len(book["files"]) + 1
        for loc, q in book["files"].items():
            if hashlib.sha256(z.read(loc)).hexdigest() != q:
                raise ValueError(loc)
    os.link(stage, target)
    stage.unlink()
    print(
        target.name,
        target.stat().st_size,
        len(book["files"]),
        "files",
        sum(t["attempts"] for t in book["runs"]),
        "attempts verified",
        sha(target),
    )


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("target")
    p.add_argument("--tags", nargs="+")
    p.add_argument("--solver", action="store_true")
    p.add_argument("--dual", nargs="+")
    main(p.parse_args())
