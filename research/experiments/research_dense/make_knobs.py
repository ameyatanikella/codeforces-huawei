#!/usr/bin/env python3
"""Make knobs.cpp: solver_v17.cpp with the dense gate removed and every dense-path setting read from env.
Defaults reproduce solver_v17_densegate_submit.cpp. Sparse instances (< 3N arcs) are never affected."""
from pathlib import Path
src = Path("../solver_v17.cpp").read_text()
def rep(old, new):
    global src
    assert src.count(old) == 1, (src.count(old), old)
    src = src.replace(old, new)
rep("static int N;", """static int N;
// Dense-path knobs (instances with N >= 100 and >= 3N precedence arcs). Defaults = V17 without the gate.
static bool DENSE = false;
static unsigned DK_SL = 12, DK_DIRT = 3650722201u, DK_HISTT = 1073741824u;
static int DK_SOFT = 1, DK_EXTRA = 1, DK_HIST = 1, DK_GLIM = 1, DK_TIGHT = -1, DK_MULT = 4;
static double DK_TGT = 1.2, DK_DECAY = 0.03;""")
rep("if (N >= 5 && b0 < (shortlist ? 3650722201u : 2018634629u)) {",
    "if (N >= 5 && b0 < (shortlist ? (DENSE ? DK_DIRT : 3650722201u) : 2018634629u)) {")
rep("if (shortlist && recent.count >= 4 && (r1 >> 32) < 1073741824u) {",
    "if (shortlist && recent.count >= 4 && (r1 >> 32) < (DENSE ? DK_HISTT : 1073741824u)) {")
rep("int glim = (shortlist || (uint32_t)(r2 >> 32) < 2576980378u) ? min(6, N) : N;",
    "int glim = ((shortlist && (!DENSE || DK_GLIM)) || (uint32_t)(r2 >> 32) < 2576980378u) ? min(6, N) : N;")
rep("const unsigned shortlist = N < 100 || arcs >= 3 * N ? 0u : (4 * arcs < N ? 5u : 12u);",
    "const unsigned shortlist = N < 100 ? 0u : arcs >= 3 * N ? DK_SL : (4 * arcs < N ? 5u : 12u);")
rep("bool soft = mainPass && shortlist && s.cost <= B;",
    "bool soft = mainPass && shortlist && s.cost <= B && (!DENSE || DK_SOFT);")
rep("fill_n(win.multiplier, N, 4);", "fill_n(win.multiplier, N, DENSE ? DK_MULT : 4);")
rep("const double extra = (mainPass && shortlist) ? initialExtraPrice(s) : 0.0;",
    "const double extra = (mainPass && shortlist && (!DENSE || DK_EXTRA)) ? initialExtraPrice(s) : 0.0;")
rep("if ((iters & 131071) == 0) {\n\t\t\t\t\t\trecent.save(peak);",
    "if ((iters & 131071) == 0 && (!DENSE || DK_HIST)) {\n\t\t\t\t\t\trecent.save(peak);")
rep("double decay = shortlist && mainPass ? 0.03 : 0.01;",
    "double decay = shortlist && mainPass ? (DENSE ? DK_DECAY : 0.03) : 0.01;")
rep("double target = (shortlist ? 1.2 : 1.0) * (mainPass ? 0.019 : 0.003) * pow(decay, frac);",
    "double target = (shortlist ? (DENSE ? DK_TGT : 1.2) : 1.0) * (mainPass ? 0.019 : 0.003) * pow(decay, frac);")
rep("bool tight = M >= N || slack*2 < ll(N)*N;",
    "bool tight = (DENSE && DK_TIGHT >= 0) ? DK_TIGHT != 0 : (M >= N || slack*2 < ll(N)*N);")
rep("\tlo.resize(N); hi.resize(N);\n",
    """\tlo.resize(N); hi.resize(N);
	DENSE = N >= 100 && M >= 3 * N;
	{
		auto kd = [](const char *k, double d) { const char *v = getenv(k); return v ? atof(v) : d; };
		DK_SL = (unsigned)kd("DK_SL", 12); DK_SOFT = (int)kd("DK_SOFT", 1); DK_MULT = (int)kd("DK_MULT", 4);
		DK_EXTRA = (int)kd("DK_EXTRA", 1); DK_HIST = (int)kd("DK_HIST", 1); DK_GLIM = (int)kd("DK_GLIM", 1);
		DK_TIGHT = (int)kd("DK_TIGHT", -1); DK_TGT = kd("DK_TGT", 1.2); DK_DECAY = kd("DK_DECAY", 0.03);
		DK_DIRT = (unsigned)(kd("DK_DIR", 0.85) * 4294967296.0 > 4294967295.0 ? 4294967295.0 : kd("DK_DIR", 0.85) * 4294967296.0);
		DK_HISTT = (unsigned)(kd("DK_HISTF", 0.25) * 4294967296.0);
		if (getenv("DK_DIR") == nullptr) DK_DIRT = 3650722201u;
		if (getenv("DK_HISTF") == nullptr) DK_HISTT = 1073741824u;
	}
""")
rep("static double DK_TGT = 1.2, DK_DECAY = 0.03;",
    "static double DK_TGT = 1.2, DK_DECAY = 0.03, DK_CLOSE = 0.85, DK_FEAS = 0.18, DK_P0 = 0.075, DK_PEND = 2.0;\nstatic int DK_SOFT2 = 0;")
rep("bool soft = mainPass && shortlist && s.cost <= B && (!DENSE || DK_SOFT);",
    "bool soft = (mainPass || (DENSE && DK_SOFT2)) && shortlist && s.cost <= B && (!DENSE || DK_SOFT);")
rep("double u = frac / 0.85;", "double u = frac / (DENSE ? DK_CLOSE : 0.85);")
rep("control = clamp(control * exp(.10 * (.18 - feasibleSamples / 32.0)), .10, 3.0);",
    "control = clamp(control * exp(.10 * ((DENSE ? DK_FEAS : .18) - feasibleSamples / 32.0)), .10, 3.0);")
rep("pressure = scale * .075 * .25 * control * pow(2.0 / .075, u * u);",
    "pressure = DENSE ? scale * DK_P0 * .25 * control * pow(DK_PEND / DK_P0, u * u) : scale * .075 * .25 * control * pow(2.0 / .075, u * u);")
rep("\t\tif (getenv(\"DK_DIR\") == nullptr) DK_DIRT = 3650722201u;",
    "\t\tDK_CLOSE = kd(\"DK_CLOSE\", 0.85); DK_FEAS = kd(\"DK_FEAS\", 0.18); DK_P0 = kd(\"DK_P0\", 0.075); DK_PEND = kd(\"DK_PEND\", 2.0); DK_SOFT2 = (int)kd(\"DK_SOFT2\", 0);\n\t\tif (getenv(\"DK_DIR\") == nullptr) DK_DIRT = 3650722201u;")
Path("knobs.cpp").write_text(src)
print("ok")
