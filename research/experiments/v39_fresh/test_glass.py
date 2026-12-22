import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

knobs = """
static double G_CUT = 0.82;
static double G_PEND = 0.747;
static double G_IP = 0.71;
static double G_CURVE = 0.11;
static double G_POW = 1.0; // frac -> pow(frac, G_POW); G_POW < 1 spends MORE time cool / in glass transition!
static double G_ORIGIN = 0.34;
"""
src = src.replace("static double INV_B=1.0;", "static double INV_B=1.0;\n" + knobs, 1)

init_g = """const double TL=atof(envs("ROUTE_TL","4.75"));
 G_CUT    = atof(envs("G_CUT", "0.82"));
 G_PEND   = atof(envs("G_PEND", "0.747"));
 G_IP     = atof(envs("G_IP", "0.71"));
 G_CURVE  = atof(envs("G_CURVE", "0.11"));
 G_POW    = atof(envs("G_POW", "1.0"));
 G_ORIGIN = atof(envs("G_ORIGIN", "0.34"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_g, 1)

assert "const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;" in src
src = src.replace("const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;",
                  "const double curve=G_CURVE,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;", 1)
assert "const double factor=2.09,initprice=0.71,pEnd=0.747;" in src
src = src.replace("const double factor=2.09,initprice=0.71,pEnd=0.747;",
                  "const double factor=2.09,initprice=G_IP,pEnd=G_PEND;", 1)
assert "nextK=30;stepK=5;origin=.34;" in src
src = src.replace("nextK=30;stepK=5;origin=.34;", "nextK=30;stepK=5;origin=G_ORIGIN;", 1)
assert "double cutoff=.82;" in src
src = src.replace("double cutoff=.82;", "double cutoff=G_CUT;", 1)

# Apply G_POW warp ONLY to cooling curve target/T (keep frac linear for stopsoft & Trellis)
old_cool = "double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,frac*(1+curve*(1-frac))*cooldown);"
new_cool = "double wf = (G_POW == 1.0) ? frac : pow(max(0.0, min(1.0, frac)), G_POW);\n    double target=factor*(shortlist?1.2:1.0)*(mainPass?0.019:0.003)*pow(decay,wf*(1+curve*(1-wf))*cooldown);"
assert old_cool in src
src = src.replace(old_cool, new_cool, 1)
old_invt = "invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));"
new_invt = "double wfT = (G_POW == 1.0) ? frac : pow(max(0.0, min(1.0, frac)), G_POW);\n   invT=1.0/(T0*pow(Tend/T0,wfT)*exp(adj));"
assert old_invt in src
src = src.replace(old_invt, new_invt, 1)

open("research/experiments/v39_fresh/solver_glass.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "-Wall", "research/experiments/v39_fresh/solver_glass.cpp", "-o", "research/experiments/v39_fresh/solver_glass"])
print("Compiled solver_glass OK!")
