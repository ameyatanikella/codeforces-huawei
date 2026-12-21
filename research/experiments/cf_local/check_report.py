"""Test judge-format rendering, both input formats, invalid records and failures."""

import sys
import tempfile
from decimal import Decimal
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import report


def check():
    a = report.historical("v36_g23")
    assert sum(x[0] for x in a.values()) == Decimal("912.0213316607")
    info = dict(mode="sim", toolchain=dict(compiler="report-test", standard="23", arch="x86_64"))
    rows = [
        dict(
            arm="copy",
            file=f"s{j}_{k}",
            sibling=str(j),
            profile=str(k),
            status="OK",
            points=str(v[0]),
            reported_cpu=str(Decimal(v[1]) / 1000),
            rss_bytes=str(v[2] * 1024 * 1024),
        )
        for j in range(4)
        for k, v in a.items()
    ]
    saved = report.read_panel
    try:
        report.read_panel = lambda tag: (info, rows[::-1])
        s = report.render("fixture", "copy", 1, "v36_g23")
        assert "MAE 0.000000    RMSE 0.000000" in s
        assert "#1: OK [4671ms, 28MB]: points 48.0960002999 score 48.0960002999" in s
        assert "Local sum for 100 attempts  3648.0853266428" in report.render("fixture", "copy")
        with tempfile.TemporaryDirectory() as temp:
            t = Path(temp) / "pasted.txt"
            lines = [r for r in s.splitlines() if r.startswith("#")]
            t.write_text(
                "\n".join(chr(92) + x.replace("]:", "]" + chr(92) + ":") + chr(92) for x in lines)
            )
            assert report.historical(str(t)) == a
            assert "MAE 0.000000    RMSE 0.000000" in report.render("fixture", "copy", None, str(t))
            t.write_text("c++23\n" + "\n".join(lines).removeprefix("#"))
            assert report.historical(str(t)) == a
            bad = [
                [lines[0].removeprefix("#"), *lines],
                lines[:-1],
                lines + lines[:1],
                [s.replace("48.0960002999", "48.0960002998", 1)],
                [s.replace("#3: OK", "#3: TLE")],
            ]
            for wrong in bad:
                t.write_text("\n".join(wrong))
                try:
                    report.historical(str(t))
                except ValueError:
                    continue
                raise AssertionError("invalid history accepted")
        rows[0].update(points="0", status="TLE")
        assert "failures 1" in report.render("fixture", "copy")
    finally:
        report.read_panel = saved
    print("Report arithmetic, input formats, replay, failed attempts and invalid histories passed.")


if __name__ == "__main__":
    check()
