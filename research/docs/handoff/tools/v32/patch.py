import sys
src=open('dev.cpp').read()
def rep(a,b):
    global src
    assert src.count(a)==1,a[:60]
    src=src.replace(a,b)
rep("""    if (s.cost + m.dC > B && m.dC > 0)
        return -numeric_limits<double>::infinity();
    return dlogq(s.G, m.dG) - (double)m.dC * INV_B - 0.002 * m.dE;""",
"""    if (V32_MU < 0) { if (s.cost + m.dC > B && m.dC > 0) return -numeric_limits<double>::infinity(); }
    else if (s.cost + m.dC > B || s.cost > B)
        return dlogq(s.G, m.dG) - (double)m.dC * INV_B - 0.002 * m.dE - V32_MU * (max(0.0, double(s.cost + m.dC - B) * INV_B) - max(0.0, double(s.cost - B) * INV_B));
    return dlogq(s.G, m.dG) - (double)m.dC * INV_B - 0.002 * m.dE;""")
rep("static inline double deltaF(", "static double V32_MU = atof(envs(\"V32_MU\", \"-1\"));\nstatic int V32_SUB = atoi(envs(\"V32_SUB\", \"0\"));\nstatic long SUBC=0,SUBW=0;\nstatic inline double deltaF(")
inc=open('subset.inc').read()
rep("static void frontierSearch(State &s, RNG &rng, int width,", inc+"\nstatic void frontierSearch(State &s, RNG &rng, int width,")
rep("""            for (int it = 0; elapsed() < TL * 0.90; ++it) {
                if (it % 3 == 0)""","""            for (int it = 0; elapsed() < TL * 0.90; ++it) {
                if (V32_SUB == 1 || (V32_SUB == 2 && it % 4 == 3)) { subsetRepair(cur, rng, 10, TL * .90); continue; }
                if (it % 3 == 0)""")
rep("    fputs(buf.c_str(), stdout);","    fputs(buf.c_str(), stdout);\n    if (VERBOSE) fprintf(stderr, \"SUB calls=%ld wins=%ld\\n\", SUBC, SUBW);")
open('dev.cpp','w').write(src)
