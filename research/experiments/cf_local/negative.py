"""Expect each inconsistent evidence change on a disposable copy to fail verification."""

import contextlib
import csv
import io
import shutil
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import OUT, effects, runner, sha, write_json
from cfbench.build import Toolchain


def audit(tc, tag):
    source = OUT / "runs" / tag
    with tempfile.TemporaryDirectory() as tmp:
        dest = Path(tmp) / "runs" / "copy"
        shutil.copytree(source, dest)
        runner.OUT = effects.OUT = Path(tmp)

        def verify():
            with contextlib.redirect_stdout(io.StringIO()):
                runner.verify(tc, "copy", workers=2)

        verify()
        print("control copy verified")

        def expected(message):
            try:
                verify()
            except ValueError as e:
                if message not in str(e):
                    raise
                print("detected", message)
                return
            raise AssertionError("missed change " + message)

        plan = dest / "plan.json"
        scores = dest / "scores.csv"
        index = dest / "checksums.json"
        with scores.open() as f:
            original = list(csv.DictReader(f))
        row = original[0]
        stem = row["file"] + "_" + row["arm"]
        for target, text in [(scores, "Changed evidence"), (plan, "Changed evidence")] + [
            (dest / (stem + ext), "Hash mismatch") for ext in (".out", ".err", ".score")
        ]:
            stored = target.read_bytes()
            target.write_bytes(stored + b" ")
            expected(text)
            target.write_bytes(stored)
        for attr, v, label in [
            ("share", ".9871", "schedule"),
            ("points", "1.501", "Score mismatch"),
            ("status", "TLE", "Inconsistent verdict"),
            ("virtual_cpu", "4.7", "Changed timing"),
            ("G", "0.000000", "Score terms"),
            ("exit", "-9", "Inconsistent verdict"),
            ("valid", "0", "Inconsistent verdict"),
            ("rss_bytes", str(260 * 1024 * 1024), "Inconsistent verdict"),
        ]:
            altered = [dict(row, **{attr: v}), *original[1:]]
            with scores.open("w", newline="") as f:
                w = csv.DictWriter(f, fieldnames=list(row))
                w.writeheader()
                w.writerows(altered)
            write_json(index, dict(zip(["plan.json", "scores.csv"], map(sha, [plan, scores]))))
            expected(label)
        runner.OUT = effects.OUT = OUT
    print("passed 13 negative tests")


if __name__ == "__main__":
    audit(Toolchain("native", "20"), sys.argv[1])
