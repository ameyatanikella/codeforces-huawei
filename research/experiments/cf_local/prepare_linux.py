"""Stage only sources and public sample files for a network-disabled GNU Linux comparison."""

import json
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import HERE, OUT, RESEARCH, ROOT, sha
from cfbench.build import source


def prepare(extra=()):
    portable = OUT / "portable"
    files = [
        HERE.parent / "cf_local.py",
        Path(__file__).with_name("check_harness.py").resolve(),
        RESEARCH / "experiments/research_shadow/picks2.json",
        RESEARCH / "experiments/research_shadow/targets.json",
        *HERE.glob("*.py"),
        *HERE.glob("*.hpp"),
        HERE / "cf36_timing.cpp",
        RESEARCH / "experiments/calib/gen_param.py",
        ROOT / "scorer/local_scorer.cpp",
        *(RESEARCH / "tests/ex").glob("*.in"),
        *(RESEARCH / "tests/ex").glob("*.out"),
        RESEARCH / "results/official_results.csv",
    ]
    files.extend(
        RESEARCH / "experiments/calib" / q
        for q in ("probe_v11_base.cpp", "probe_v11_o3.cpp", "probe_mem.cpp")
    )
    files.extend(
        source(q)
        for q in (
            "v4",
            "v6",
            "v10",
            "v17",
            "v17q",
            "v17d",
            "v20",
            "v20cf",
            "v26b",
            "v27b",
            "v36",
            "v36b",
            "v36d",
            "v37",
            *extra,
        )
    )
    if (HERE / "profiles.json").exists():
        files.append(HERE / "profiles.json")
    proof = {}
    for p in files:
        k = p.relative_to(ROOT)
        target = portable / k
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(p, target)
        proof[str(k)] = sha(target)
    (portable / "manifest.json").write_text(json.dumps(proof, sort_keys=True, indent=1) + "\n")
    print(portable, len(proof), "source and example files")


if __name__ == "__main__":
    prepare(sys.argv[1:])
