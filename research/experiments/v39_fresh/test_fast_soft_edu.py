import os, subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read().replace("\r\n", "\n")

knobs = """
static double FE_T0S = 1.0, FE_TES = 1.0, FE_FAC = 1.0, FE_FADE = 0.05;
static double FE_IPS = 1.0, FE_PEND = 0.747, FE_ORIG = 0.34, FE_PIV = 0.018;
static double FE_CUT = 0.96;
"""
src = src.replace("static double INV_B=1.0;", "static double INV_B=1.0;\n" + knobs, 1)
init_fe = """const double TL=atof(envs("ROUTE_TL","4.75"));
 FE_T0S  = atof(envs("FE_T0S",  "1.0"));
 FE_TES  = atof(envs("FE_TES",  "1.0"));
 FE_FAC  = atof(envs("FE_FAC",  "1.0"));
 FE_FADE = atof(envs("FE_FADE", "0.05"));
 FE_IPS  = atof(envs("FE_IPS",  "1.0"));
 FE_PEND = atof(envs("FE_PEND", "0.747"));
 FE_ORIG = atof(envs("FE_ORIG", "0.34"));
 FE_PIV  = atof(envs("FE_PIV",  "0.018"));
 FE_CUT  = atof(envs("FE_CUT",  "0.96"));
"""
src = src.replace('const double TL=atof(envs("ROUTE_TL","4.75"));', init_fe, 1)

src = src.replace("const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=0.05;",
                  "const double curve=0.11,cooldown=1,stopsoft=0.982,CH=0.059,fade=FE_FADE;", 1)
src = src.replace("const double factor=2.09,initprice=0.71,pEnd=0.747;",
                  "const double factor=2.09*FE_FAC,initprice=0.71*FE_IPS,pEnd=FE_PEND;", 1)
src = src.replace("nextK=30;stepK=5;origin=.34;", "nextK=30;stepK=5;origin=FE_ORIG;", 1)
src = src.replace("const double ramp=lose*1.875,pivot=.018;", "const double ramp=lose*1.875,pivot=FE_PIV;", 1)
src = src.replace("double T0=adapt?scale*(mainPass?0.38:0.135):heat*estimateT0(s,rng,1);",
                  "double T0=adapt?scale*(mainPass?0.38*FE_T0S:0.135):heat*estimateT0(s,rng,1);", 1)
src = src.replace("double Tend=adapt?scale*0.055:T0*1e-4;",
                  "double Tend=adapt?scale*0.055*FE_TES:T0*1e-4;", 1)
src = src.replace("double cutoff=.82;", "double cutoff=FE_CUT;", 1)

open("research/experiments/v39_fresh/solver_fe.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v39_fresh/solver_fe.cpp", "-o", "research/experiments/v39_fresh/solver_fe"])
print("Compiled solver_fe OK!")

configs = [
    ("v38_def",   {}),
    ("fe_fast1",  {"FE_T0S":"0.75", "FE_TES":"0.85", "FE_FAC":"0.80", "FE_IPS":"0.50", "FE_PEND":"0.45", "FE_ORIG":"0.12", "FE_PIV":"0.005", "FE_CUT":"0.94"}),
    ("fe_fast2",  {"FE_T0S":"0.60", "FE_TES":"0.75", "FE_FAC":"0.65", "FE_IPS":"0.35", "FE_PEND":"0.35", "FE_ORIG":"0.06", "FE_PIV":"0.002", "FE_CUT":"0.96"}),
    ("fe_fast3",  {"FE_T0S":"0.85", "FE_TES":"0.90", "FE_FAC":"0.90", "FE_IPS":"0.70", "FE_PEND":"0.55", "FE_ORIG":"0.15", "FE_PIV":"0.005", "FE_CUT":"0.95"}),
]

for tl in ["0.35", "0.50"]:
    print(f"\n=== Fast Educator Test at TL={tl}s ===")
    for name, env_e in configs:
        row = f"  {name:10s}"
        tot = 0.0
        for f in ["p03_s00_N497", "p10_s00_N497", "p23_s00_N497"]:
            inp = f"bin/cf_local/cases/s1217a/{f}.in"
            env = os.environ.copy(); env["ROUTE_TL"] = tl; env["ROUTE_RNG"] = "12345"; env.update(env_e)
            out = subprocess.check_output(["research/experiments/v39_fresh/solver_fe"], stdin=open(inp), env=env, text=True)
            open("/tmp/fe.out", "w").write(out)
            sc = subprocess.check_output(["bin/scorer", inp, "/tmp/fe.out"], text=True)
            pts = float([l for l in sc.splitlines() if l.startswith("points:")][0].split()[1])
            tot += pts
            row += f"  {f[:3]}={pts:7.4f}"
        print(f"{row}  | sum={tot:8.4f}")
