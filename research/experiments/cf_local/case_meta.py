"""Concise inventory of the proposed or frozen families with their generator parameters."""

import csv
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench.families import DEFAULTS
from cfbench import sha, RESEARCH

for config in sys.argv[1:]:
    p = Path(config)
    models = json.loads(p.read_text())["profiles"]
    d = RESEARCH / "results/cf_local"
    d.mkdir(parents=True, exist_ok=True)
    output = d / (p.stem + ".csv")
    with output.open("w", newline="") as f:
        w = csv.DictWriter(f, ["profile", "slot", "n", "family", *sorted(DEFAULTS.keys())])
        w.writeheader()
        for model in models:
            r = model.copy()
            w.writerow(
                {**{k: r[k] for k in ("profile", "slot", "n", "family")}, **(DEFAULTS | r["params"])}
            )
    print(p, sha(p), len(models), min(r["n"] for r in models), max(r["n"] for r in models))
