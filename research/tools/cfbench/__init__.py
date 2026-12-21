"""Local Codeforces 2291A simulator. No network access or submission path."""

import hashlib
import json
import os
import platform
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
RESEARCH = ROOT / "research"
CF = RESEARCH / "experiments/cf_local"
OUT = Path(os.getenv("CF_LOCAL_DIR", str(ROOT / "bin/cf_local"))).resolve()
SCORER = ROOT / "scorer/local_scorer.cpp"
SCORER_HASH = "b667d71cbbe894311f16f688139922a632a0dd3aace1f9dc83758a8df46cd22e"
LIMIT = 5.0
RAM = 256 * 1024 * 1024


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def write_json(path, obj):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = path.with_suffix(path.suffix + f".tmp{os.getpid()}")
    temp.write_text(json.dumps(obj, indent=2, sort_keys=True) + "\n")
    temp.replace(path)


def worker_count(n):
    # Project limit is half the physical cores. Respect more restrictive hosts.
    cores = None
    if platform.system() == "Darwin":
        p = subprocess.run(["sysctl", "-n", "hw.physicalcpu"], capture_output=True, text=True)
        if p.returncode == 0 and p.stdout.strip().isdigit():
            cores = int(p.stdout.strip())
        elif os.cpu_count() == 18:
            # Physical count independently checked on the 18-core Apple host.
            cores = 18
    else:
        cpuinfo = Path("/proc/cpuinfo")
        if cpuinfo.exists():
            pairs = set()
            for section in cpuinfo.read_text().split("\n\n"):
                line = dict(x.strip().split(":", 1) for x in section.splitlines() if ":" in x)
                d = {k.strip(): v.strip() for k, v in line.items()}
                if "core id" in d:
                    pairs.add((d.get("physical id", "0"), d["core id"]))
            cores = len(pairs) or None
    if not cores:
        cores = max(1, (os.cpu_count() or 2) // 2)
    cap = max(1, min(cores // 2, 9))
    if n is not None and (not 1 <= n <= cap):
        raise ValueError(f"Choose 1..{cap} workers for this host.")
    return min(cap, 6) if n is None else n
