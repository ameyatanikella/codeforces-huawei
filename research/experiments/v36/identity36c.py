"""Verify the byte-identical launch copy and recognize a single observed space."""

from pathlib import Path
import hashlib, json

WORK = Path(__file__).resolve().parent
REFERENCE = WORK / "release/v36c.cpp"
CURRENT = WORK.parents[2] / "versions/compact/v36c.cpp"


def verify_release():
    frozen = json.loads((WORK / "v36c.lock.json").read_text())
    orig = REFERENCE.read_bytes()
    if hashlib.sha256(orig).hexdigest() != frozen["sha256"]:
        raise ValueError("Changed launch copy")
    now = CURRENT.read_bytes()
    if now == orig:
        return 0
    if (
        hashlib.sha256(now).hexdigest()
        != "125c23d081c25962506ca9bd7424baf5bdaa197d158dbb167218662234becd3d"
        or now != orig[:316] + b" " + orig[316:]
        or orig[315:322] != b";static"
    ):
        raise ValueError("Unknown change to the working copy")
    return 1


if __name__ == "__main__":
    print("Verified archived source. Spaces added to working copy", verify_release())
