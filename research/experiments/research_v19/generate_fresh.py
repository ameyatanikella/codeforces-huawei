#!/usr/bin/env python3
"""Generate the fixed V19 holdout from the V18 family manifests."""

import argparse
from pathlib import Path
from tempfile import NamedTemporaryFile

from gen_param import make, parse


ROOT = Path(__file__).resolve().parent
SEED_OFFSET = 91949117


def main(destination_root=ROOT / "fresh", seed_offset=SEED_OFFSET):
    for family in ("hard", "fp"):
        manifest = ROOT / f"{family}set.manifest"
        destination = destination_root / family
        destination.mkdir(parents=True, exist_ok=True)
        for line in manifest.read_text().splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            name, size, seed, *params = line.split()
            instance = make(int(size), str(int(seed) + seed_offset), parse(params)).encode()
            path = destination / f"{name}.in"
            if path.exists() and path.read_bytes() == instance:
                continue
            with NamedTemporaryFile(dir=destination, delete=False) as temporary:
                temporary.write(instance)
            Path(temporary.name).replace(path)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, default=ROOT / "fresh")
    parser.add_argument("--seed-offset", type=int, default=SEED_OFFSET)
    args = parser.parse_args()
    main(args.output, args.seed_offset)
