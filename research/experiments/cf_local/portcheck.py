"""Use the host scorer on runs in a container output root without changing their evidence."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from cfbench import OUT, RESEARCH, effects, runner
from cfbench.build import Toolchain


def run(tag, folder):
    tc = Toolchain("native", "20")
    inputs = RESEARCH / "tests/ex" if folder == "public" else OUT / "cases" / folder
    schedule = None
    for language in ("20", "23"):
        effects.OUT = runner.OUT = OUT / ("gnu" + language)
        p, results = effects.read_panel(tag)
        assert p["toolchain"]["standard"] == language and p["toolchain"]["arch"] == "x86_64"
        assert p["toolchain"]["os"] == "Linux" and "-static" in p["toolchain"]["flags"]
        if schedule:
            assert p["schedule"] == schedule
        schedule = p["schedule"]
        runner.verify(tc, tag, workers=3, inputs=inputs)
        print("Verified from Linux GCC", p["toolchain"]["compiler"], len(results), "attempts")
    effects.OUT = runner.OUT = OUT


if __name__ == "__main__":
    run(*sys.argv[1:])
