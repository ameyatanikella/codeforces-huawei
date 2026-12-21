import sys
SUB, MU = sys.argv[1]=='1', sys.argv[2]=='1'
src=open('v31_tabs.cpp').read()
def rep(a,b):
    global src
    assert src.count(a)==1,a[:70]; src=src.replace(a,b)
hdr=["//","// v3.2 (budget-gated additions; everything else is v3.1):"]
if MU: hdr.append("//   * when the route uses >= 88% of B at the start of the main anneal, moves that cross B are\n//     penalised (excess cost counted twice) instead of rejected; only feasible routes are kept as best")
if SUB: hdr.append("//   * when the incumbent uses >= 88% of B at the 85% mark, the DP-neighbourhood phase is replaced by\n//     exact-cost Pareto repair: up to 10 separated agents chosen by directed insertion value are\n//     permuted among their slots with <= 6 nondominated (cost, gain, risk) labels per subset mask")
rep("//\n// Environment (all optional", "\n".join(hdr)+"\n//\n// Environment (all optional")
if MU:
    rep("""	if (s.cost + m.dC > B && m.dC > 0)
		return -numeric_limits<double>::infinity();
	return dlogq(s.G, m.dG) - (double)m.dC * INV_B - 0.002 * m.dE;""",
"""	double d = dlogq(s.G, m.dG) - (double)m.dC * INV_B - 0.002 * m.dE;
	if (s.cost + m.dC <= B && s.cost <= B)
		return d;
	if (!SOFT_BUDGET) // never cross the budget upward; if over budget, only cost-reducing moves pass
		return m.dC > 0 ? -numeric_limits<double>::infinity() : d;
	return d - (max(0.0, double(s.cost + m.dC - B) * INV_B) - max(0.0, double(s.cost - B) * INV_B));""")
    rep("\t// never cross the budget upward; if still over budget, only cost-reducing moves may pass\n","")
    rep("static inline double deltaF(","static bool SOFT_BUDGET = false; // v3.2: penalise budget excess instead of rejecting it\nstatic inline double deltaF(")
if SUB:
    rep("static void frontierSearch(State &s, RNG &rng, int width,", open('subset_tabs.inc').read().replace("\t++SUBC;\n","").replace("\t++SUBW;\n","")+"\nstatic void frontierSearch(State &s, RNG &rng, int width,")
gate0 = "\t\t\tSOFT_BUDGET = (double)cur.cost / B >= 0.88;\n" if MU else ""
rep("""		if (mode == "anneal") {
			anneal(cur, rng, TL * 0.72, 0.7);""","""		if (mode == "anneal") {
"""+gate0+"""			anneal(cur, rng, TL * 0.72, 0.7);""")
if SUB:
    rep("""			cur = BEST.p.empty() ? cur : BEST;
			for (int it = 0; elapsed() < TL * 0.90; ++it) {
				if (it % 3 == 0)""","""			cur = BEST.p.empty() ? cur : BEST;
			const bool tight = (double)cur.cost / B >= 0.88;
			for (int it = 0; elapsed() < TL * 0.90; ++it) {
				if (tight)
					subsetRepair(cur, rng, 10, TL * 0.90);
				else if (it % 3 == 0)""")
open(sys.argv[3],'w').write(src)
