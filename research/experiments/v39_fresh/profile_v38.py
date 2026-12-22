import subprocess

src = open("research/sources/former_names/solver_v38_original.cpp").read()

counters = """
static long C_IT=0, C_ACC=0, C_REJ_OBJ=0, C_REJ_BUD=0, C_REJ_WIN=0, C_REJ_PREC=0;
static long C_LIFT_OK=0, C_CHAIN_CALL=0, C_CHAIN_OK=0, C_HB_OK=0, C_BR_OK=0, C_PIV_OK=0;
static double T_SNAP[11];
static int NEXT_SNAP = 0;
"""
src = src.replace("static double INV_B=1.0;", "static double INV_B=1.0;\n" + counters, 1)

# Record BEST_F at 10% intervals inside anneal
snap_code = """
    double frac=(t-start)*invDur;fraction=frac;
    while(mainPass && NEXT_SNAP <= 10 && frac >= NEXT_SNAP * 0.1) {
        T_SNAP[NEXT_SNAP++] = BEST.p.empty() ? s.F() : BEST_F;
    }
"""
assert "double frac=(t-start)*invDur;fraction=frac;" in src
src = src.replace("double frac=(t-start)*invDur;fraction=frac;", snap_code, 1)

# Count rejections in soft branch
old_soft = """   if(d+coin+pressure*old<=0){rescue(0);continue;}
   auto reject=[&](int x){
    return d+coin<=pressure*x;
   }
   ;
   int diff=win.delta(s,m,old,reject);
   if(diff==WindowPenalty::forbidden||reject(diff))continue;
   if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){
    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){
     accepted++;if(!win.total)offerBest(s);
    }
    continue;
   }"""
new_soft = """   C_IT++;
   if(!isfinite(d)){C_REJ_BUD++; continue;}
   if(d+coin+pressure*old<=0){C_REJ_OBJ++; rescue(0);continue;}
   auto reject=[&](int x){
    return d+coin<=pressure*x;
   }
   ;
   int diff=win.delta(s,m,old,reject);
   if(diff==WindowPenalty::forbidden||reject(diff)){C_REJ_WIN++; continue;}
   if(!(m.type==2?fourPrec(s,m):m.type?precedenceSwap(s,m):precedenceBlock(s,m))){
    C_REJ_PREC++;
    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){
     C_LIFT_OK++; accepted++;if(!win.total)offerBest(s);
    }
    continue;
   }
   C_ACC++;"""
assert old_soft in src
src = src.replace(old_soft, new_soft, 1)

assert "if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){" in src
src = src.replace("if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){", "C_CHAIN_CALL++; if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){C_CHAIN_OK++;", 1)

# Print stats to stderr before return 0
pr = """
 fprintf(stderr, "IT=%ld ACC=%ld OBJ=%ld BUD=%ld WIN=%ld PREC=%ld LIFT=%ld CH=%ld/%ld | F: ",
         C_IT, C_ACC, C_REJ_OBJ, C_REJ_BUD, C_REJ_WIN, C_REJ_PREC, C_LIFT_OK, C_CHAIN_OK, C_CHAIN_CALL);
 for(int i=0;i<NEXT_SNAP;i++) fprintf(stderr, "%.4f ", 100.0*exp(T_SNAP[i]));
 fprintf(stderr, "-> %.4f\\n", 100.0*exp(BEST_F));
 return 0;
"""
src = src.replace(" return 0;\n}", pr + "}", 1)

open("research/experiments/v39_fresh/prof_v38.cpp", "w").write(src)
subprocess.check_call(["g++", "-O3", "-march=native", "-std=c++23", "research/experiments/v39_fresh/prof_v38.cpp", "-o", "research/experiments/v39_fresh/prof_v38"])
