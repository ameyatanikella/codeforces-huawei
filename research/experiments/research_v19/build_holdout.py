#!/usr/bin/env python3
"""Build shortlisted candidates with constant switches and the release clock."""

import os
from pathlib import Path
import subprocess


ROOT = Path(__file__).resolve().parent
CANDIDATES = ((2, 8), (3, 4), (4, 2))


def compile_solver(source, executable):
    subprocess.run(
        [os.getenv("CXX", "clang++"), "-std=c++20", "-O3", "-Wall", "-Wextra",
         str(source), "-o", str(executable)],
        check=True,
    )


def main():
    release = (ROOT.parent / "solver_v17.cpp").read_text()
    timer = release[release.index("#if defined(_WIN32)"):release.index("struct RNG {")]
    compile_solver(ROOT.parent / "solver_v17_submit.cpp", ROOT / "release17")
    for experiment, arm in CANDIDATES:
        variant = (ROOT / f"exp{experiment}.cpp").read_text()
        start = variant.index("static double elapsed()")
        end = variant.index("struct RNG {", start)
        variant = variant[:start] + timer + variant[end:]
        switch = 'ARM = atoi(envs("ARM", "0"));'
        assert variant.count(switch) == 1
        assert variant.count("static int ARM = 0;") == 1
        variant = variant.replace("static int ARM = 0;", f"static constexpr int ARM = {arm};")
        variant = variant.replace(f"\t{switch}\n", "")
        name = ROOT / f"holdout{experiment}_{arm}"
        source = name.with_suffix(".cpp")
        source.write_text(variant)
        compile_solver(source, name)


if __name__ == "__main__":
    main()
