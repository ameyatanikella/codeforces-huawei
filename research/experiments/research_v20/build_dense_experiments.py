#!/usr/bin/env python3
"""Build focused dense-precedence search experiments from V17 Densegate."""

import argparse
from pathlib import Path
import os
import subprocess
import sys


ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT.parent / "research_v19"))
from build_forced_join import add_diagnostics, insert_once


def build(source, name):
    target = ROOT / name
    path = target.with_suffix(".cpp")
    path.write_text(source)
    subprocess.run([os.getenv("CXX", "clang++"), "-std=c++20", "-O3", "-Wall", "-Wextra",
                    str(path), "-o", str(target)], check=True)


def soft_arcs(source, high):
    code = (ROOT / "precedence_delta.inc").read_text()
    source = insert_once(source, "static void anneal(State", code + "\nstatic void anneal(State")
    source = insert_once(
        source, "\tbool soft = mainPass && shortlist && s.cost <= B;",
        f"\tbool soft = mainPass && shortlist && s.cost <= B;\n"
        "\tconst bool softArcs = soft && arcs >= 3 * N;\n"
        f"\tint violations = 0;\n\tlong dagMoves = 0;\n\tdouble arcPrice = 0.;",
    )
    source = insert_once(source, "if (!win.total) return;", "if (!win.total && !violations) return;")
    source = insert_once(
        source, "win.total = 0;\n\t\tofferBest(s);",
        "win.total = violations = 0;\n\t\tofferBest(s);",
    )
    source = insert_once(
        source, "pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);",
        f"pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);\n"
        f"\t\t\t\t\tif (softArcs) arcPrice = scale * ({0.45 if high else 0.18} + "
        f"{4.0 if high else 2.6} * u * u);",
    )
    source = insert_once(
        source, "if (coin >= fastAccept((d + pressure * old) * invT)) continue;",
        "if (coin >= fastAccept((d + pressure * old + arcPrice * violations) * invT)) continue;\n"
        "\t\t\tint defect = softArcs ? precedenceDelta(s, m) : 0;\n"
        "\t\t\tif (defect + violations > 12) continue;\n"
        "\t\t\tdouble penalized = d - arcPrice * defect;",
    )
    source = insert_once(source, "(d - pressure * x) * invT", "(penalized - pressure * x) * invT")
    source = insert_once(
        source, "if (!(m.type ? precedenceSwap(s, m) : precedenceBlock(s, m))) continue;",
        "if (!softArcs && !(m.type ? precedenceSwap(s, m) : precedenceBlock(s, m))) continue;\n"
        "\t\t\tviolations += defect;\n\t\t\tdagMoves += violations > 0;",
    )
    source = insert_once(source, "if (!win.total && (d > 0", "if (!win.total && !violations && (d > 0")
    return insert_once(
        source, "BADN = 0;\n\tif (VERBOSE) fprintf(stderr, \"anneal:",
        "BADN = 0;\n\tif (VERBOSE && softArcs) fprintf(stderr, \"precedence: relaxed=%ld\\n\", dagMoves);\n"
        "\tif (VERBOSE) fprintf(stderr, \"anneal:",
    )


def forced_join(source):
    code = (ROOT.parent / "research_v19" / "forced_join.inc").read_text()
    source = insert_once(source, "static void anneal(State",
                         code + "\nstatic JoinRepairStats joinStats;\n\nstatic void anneal(State")
    anchor = "\t\t\tinvT = 1.0 / (T0 * pow(Tend / T0, frac) * exp(adj));"
    source = insert_once(
        source, anchor,
        anchor + "\n\t\t\tif (shortlist && !soft && s.cost <= B && iters && !(iters & 65535))\n"
        "\t\t\t\tforcedJoinPass(s, rng, min(deadline, t + 0.002), joinStats, invT * .65);",
    )
    return add_diagnostics(source)


def meetings(source, cadence):
    source = insert_once(source, "static inline bool feasibleMove",
                         (ROOT / "meeting_move.inc").read_text() + "\nstatic inline bool feasibleMove")
    source = insert_once(
        source, "return m.type == 0 ? feasibleBlock(s, m) : feasibleSwap(s, m);",
        "if (m.type >= 2) return feasibleMeeting(s, m);\n"
        "\treturn m.type == 0 ? feasibleBlock(s, m) : feasibleSwap(s, m);",
    )
    source = insert_once(source, "else applySwap(s, m);",
                         "else if (m.type == 1) applySwap(s, m);\n\telse applyMeeting(s, m);")
    source = insert_once(source, "static double estimateT0",
                         (ROOT / "meeting_proposal.inc").read_text() + "\nstatic double estimateT0")
    source = insert_once(
        source, "if (m.type) {\n\t\t\tint x = s.p[a], y = s.p[c];",
        "if (m.type >= 2) {\n"
        "\t\t\tint u = distance(s.p[a], b - (m.type == 2));\n"
        "\t\t\tint v = distance(s.p[c], b - (m.type == 3));\n"
        "\t\t\tif (max(u, v) > 8) return forbidden;\n"
        "\t\t\tint change = -old + weight[a] * u + weight[c] * v;\n"
        "\t\t\tif (reject(change) || !run(a + 1, b - 1, -1, change, reject) ||\n"
        "\t\t\t    !run(b, c - 1, 1, change, reject)) return forbidden;\n"
        "\t\t\treturn change;\n\t\t}\n"
        "\t\tif (m.type == 1) {\n\t\t\tint x = s.p[a], y = s.p[c];",
    )
    source = insert_once(source, "if (m.type) {\n\t\t\trefresh(s, a);",
                         "if (m.type == 1) {\n\t\t\trefresh(s, a);")
    source = insert_once(
        source, "if (!propose(s, rng, m, shortlist)) continue;",
        f"bool meet = shortlist && !(iters & {cadence - 1}) && "
        "proposeMeeting(s, rng, m, shortlist, soft, price);\n"
        "\t\tif (!meet && !propose(s, rng, m, shortlist)) continue;",
    )
    source = insert_once(
        source, "if (!(m.type ? precedenceSwap(s, m) : precedenceBlock(s, m))) continue;",
        "if (!(meet ? precedenceMeeting(s, m) : "
        "(m.type ? precedenceSwap(s, m) : precedenceBlock(s, m)))) continue;",
    )
    return source


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--only", nargs="+")
    args = parser.parse_args()
    source = (ROOT / "v17dg.cpp").read_text()
    for tag, variant in (
        ("dg_ctrl", lambda: source),
        ("dg_force", lambda: forced_join(source)),
        ("dg_arc", lambda: soft_arcs(source, False)),
        ("dg_arc_hi", lambda: soft_arcs(source, True)),
        ("dg_meet", lambda: meetings(source, 8)),
        ("dg_meet_sparse", lambda: meetings(source, 32)),
        ("dg_meet_ahead", lambda: "#define MEETING_LOOK_AHEAD\n" + meetings(source, 32)),
    ):
        if not args.only or tag in args.only:
            build(variant(), tag)


if __name__ == "__main__":
    main()
