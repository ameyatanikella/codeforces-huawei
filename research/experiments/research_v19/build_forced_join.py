#!/usr/bin/env python3
"""Build a matched CPU-clock baseline and two forced-join schedules."""

import argparse
from pathlib import Path
from build_holdout import compile_solver


ROOT = Path(__file__).resolve().parent


def insert_once(source, anchor, replacement):
    assert source.count(anchor) == 1, anchor
    return source.replace(anchor, replacement, 1)


def build(name, source):
    target = ROOT / name
    code = target.with_suffix(".cpp")
    code.write_text(source)
    compile_solver(code, target)


def main():
    parser = argparse.ArgumentParser()
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--anneal", action="store_true")
    mode.add_argument("--full", action="store_true")
    args = parser.parse_args()
    original = (ROOT / "v17.cpp").read_text()
    if not args.full:
        build("forced_control", original)
    code = (ROOT / "forced_join.inc").read_text()
    if args.anneal or args.full:
        source = insert_once(original, "static void anneal(State",
                             code + "\nstatic JoinRepairStats joinStats;\n\nstatic void anneal(State")
        anchor = "\t\t\tinvT = 1.0 / (T0 * pow(Tend / T0, frac) * exp(adj));"
        source = insert_once(
            source, anchor,
            anchor + "\n\t\t\tif (shortlist && !soft && s.cost <= B && iters && !(iters & 65535))\n"
            "\t\t\t\tforcedJoinPass(s, rng, min(deadline, t + 0.002), joinStats, invT * .65);",
        )
        if args.full:
            release = (ROOT.parent / "solver_v17.cpp").read_text()
            timer = release[release.index("#if defined(_WIN32)"):release.index("struct RNG {")]
            start = source.index("static double elapsed()")
            end = source.index("struct RNG {", start)
            source = source[:start] + timer + source[end:]
            compile_solver(ROOT.parent / "solver_v17_submit.cpp", ROOT / "release17")
        build("forced_full" if args.full else "forced_anneal", add_diagnostics(source))
        return
    source = insert_once(original, "// Contract chains,", code + "\n// Contract chains,")
    source = insert_once(source, "\tbool exact = N <= 10",
                         "\tJoinRepairStats joinStats;\n\tbool exact = N <= 10")
    source = insert_once(
        source, "\t\t\t\tif (pass % 3 != 0) {",
        "\t\t\t\tif (pass % 3 == 1) {\n"
        "\t\t\t\t\tforcedJoinPass(s, joins, TL * .997, joinStats);\n"
        "\t\t\t\t\tcontinue;\n\t\t\t\t}\n"
        "\t\t\t\tif (pass % 3 != 0) {",
    )
    source = add_diagnostics(source)
    build("forced_late", source)
    source = insert_once(
        source, "\t\t\t\tif (op == 0) frontierSearch",
        "\t\t\t\tif (op == 0 && N >= 30) forcedJoinPass(cur, rng, TL * .985, joinStats);\n"
        "\t\t\t\telse if (op == 0) frontierSearch",
    )
    build("forced_wide", source)


def add_diagnostics(source):
    return insert_once(
        source, "\tconst vector<int> &out =",
        "\tif (VERBOSE) fprintf(stderr, \"forced_join: tried=%d improved=%d available=%d accepted=%d\\n\",\n"
        "\t                     joinStats.solved, joinStats.improved, joinStats.available, joinStats.accepted);\n"
        "\tconst vector<int> &out =",
    )


if __name__ == "__main__":
    main()
