"""Freeze the submitted trial of the two-sided rotation solver, retaining v36c."""

import json
import sys
from pathlib import Path
from candidatec import make, sha, immutable, ROOT, read_panel
from identity36c import verify_release

verify_release()
meta, readable, small = make("rotary", check=True)
tag = "structure01"
plan, obs = read_panel(tag)
arm = next(a for a in plan["arms"] if a["name"] == "j1")
assert sum(r["arm"] == "j1" and r["status"] == "OK" for r in obs) == 50
assert meta["crlf"] <= 65536
assert not any(word in small.read_text() for word in ["fprintf(stderr", "ROUTE_TEST"])
assert Path("pivotcheck.log").read_text().startswith("Compared 5980")
assert meta["sha256"] == "34be5b0d98f0be161b0d23dfd6b985b94bd02af52e39f978e5930240fbd3a372"
check = "--verify" in sys.argv
immutable(ROOT / "versions/compact/v36d.cpp", small.read_bytes(), check)
immutable(Path("release/v36d.cpp"), small.read_bytes(), check)
original = readable.read_text()
assert original.count("Routing v36c.") == 1
source = original.replace("Routing v36c.", "Routing v36d.")
immutable(ROOT / "research/sources/former_names/solver_v36d.cpp", source, check)
immutable(
    Path("v36d.lock.json"),
    json.dumps(
        dict(
            **meta,
            study=tag,
            study_arm="j1",
            study_source=arm["source_sha"],
            published_source=sha(ROOT / "research/sources/former_names/solver_v36d.cpp"),
        ),
        indent=2,
        sort_keys=True,
    )
    + "\n",
    check,
)
print("v36d", meta["bytes"], meta["lines"], meta["crlf"], meta["sha256"])
