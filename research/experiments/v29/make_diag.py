with open('research/sources/former_names/solver_v27.cpp') as f:
    src = f.read()

diag_header = '''
static double F_SEED=0,F_SA25=0,F_SA50=0,F_SA75=0,F_SAEND=0,F_SPLICE=0,F_CHART=0,F_MAOM=0,F_POLISH=0;
static double QG_INIT=0;
static long OP_BEST[12]={};
static int CUR_OP=0;
static double MAOM_GAIN[6]={};
static int MAOM_CALLS[6]={};
static long SA_ITERS=0,SA_ACC=0,CHAIN_CALLS=0,CHAIN_OK=0;
static int SA_MARK=0;
'''

src = src.replace('static State BEST;', diag_header + 'static State BEST;', 1)
src = src.replace(
    'if(f>BEST_F){\n  BEST_F=f;\n  BEST=s;\n }',
    'if(f>BEST_F){\n  BEST_F=f;\n  BEST=s;\n  OP_BEST[CUR_OP]++;\n }',
    1
)

# Track SA milestones
src = src.replace(
    'double frac=(t-start)*invDur;fraction=frac;',
    'double frac=(t-start)*invDur;fraction=frac;\n   if(SA_MARK==0&&frac>=0.25){F_SA25=BEST_F;SA_MARK=1;}\n   if(SA_MARK==1&&frac>=0.50){F_SA50=BEST_F;SA_MARK=2;}\n   if(SA_MARK==2&&frac>=0.75){F_SA75=BEST_F;SA_MARK=3;}',
    1
)

# Track which SA operator ran
src = src.replace(
    'if(shortlist&&iters%GRate==0){\n   if(!heatBath',
    'CUR_OP=1;\n  if(shortlist&&iters%GRate==0){\n   CUR_OP=2;if(!heatBath',
    1
)
src = src.replace(
    '}else if(shortlist && (rng.s>>60)<(unsigned)mode){\n   if(!((rng.s&7)?braid',
    '}else if(shortlist && (rng.s>>60)<(unsigned)mode){\n   CUR_OP=3;if(!((rng.s&7)?braid',
    1
)
src = src.replace(
    '}else if(shortlist && int((rng.s>>60))<mode+fq){\n   if((int)(rng.s>>48&15)<chance){\n    if(!fan',
    '}else if(shortlist && int((rng.s>>60))<mode+fq){\n   if((int)(rng.s>>48&15)<chance){\n    CUR_OP=4;if(!fan',
    1
)
src = src.replace(
    '}else if(!quick(s,rng,m))continue;',
    '}else{CUR_OP=5;if(!quick(s,rng,m))continue;}',
    1
)
src = src.replace(
    '}else if(!propose(s,rng,m,shortlist))continue;',
    '}else{CUR_OP=6;if(!propose(s,rng,m,shortlist))continue;}',
    1
)
src = src.replace(
    'if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){',
    'CHAIN_CALLS++;CUR_OP=7;if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){CHAIN_OK++;',
    1
)
src = src.replace(
    'if(!m.type&&int(rng.s>>50&15)<liftR&&lift(',
    'CUR_OP=8;if(!m.type&&int(rng.s>>50&15)<liftR&&lift(',
    1
)
src = src.replace(
    'closeWindows();\n offerBest(s);',
    'SA_ITERS=iters;SA_ACC=accepted;closeWindows();\n CUR_OP=9;offerBest(s);',
    1
)

# Main milestones
src = src.replace(
    'anneal(cur,rng,TL*(N<50?.962:cutoff),.7);',
    'F_SEED=BEST_F;QG_INIT=Qsum+cur.G;\n   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);\n   F_SAEND=BEST_F;',
    1
)
src = src.replace(
    'while(!BEST.p.empty()&&elapsed()<TL*until){',
    'F_SPLICE=BEST_F;CUR_OP=10;\n   while(!BEST.p.empty()&&elapsed()<TL*until){',
    1
)
src = src.replace(
    'const double maomStop=TL*0.985;',
    'F_CHART=BEST_F;CUR_OP=11;\n   const double maomStop=TL*0.985;',
    1
)
src = src.replace(
    'double dg=max(0.0,BEST_F-f0);',
    'double dg=max(0.0,BEST_F-f0);MAOM_GAIN[op]+=dg;MAOM_CALLS[op]++;',
    1
)
src = src.replace(
    'State s=BEST.p.empty()?cur:BEST;\n  polish(s,TL*0.994);',
    'F_MAOM=BEST_F;\n  State s=BEST.p.empty()?cur:BEST;\n  polish(s,TL*0.994);',
    1
)
src = src.replace(
    'fputs(buf.c_str(),stdout);',
    '''F_POLISH=BEST_F;
 int inPref=0,inTop5=0;
 for(int i=0;i+1<N;i++){
  int u=out[i],v=out[i+1];
  for(int k=0;k<(int)preferred[u].size();k++)if(preferred[u][k]==v){inPref++;if(k<5)inTop5++;break;}
 }
 double QG_FIN=Qsum+(BEST.p.empty()?cur.G:BEST.G);
 auto toPts=[&](double f){return isfinite(f)?100.0*exp(f)/U:0.0;};
 fprintf(stderr,"DIAG N=%d iters=%ld acc=%ld ch=%ld/%ld QG=%.1f->%.1f(est=%.1f) pref=%.1f%%(top5=%.1f%%) pts=%.4f|%.4f|%.4f|%.4f|%.4f|%.4f|%.4f|%.4f|%.4f ops=%ld,%ld,%ld,%ld,%ld,%ld,%ld maom=%.5f(%d),%.5f(%d),%.5f(%d),%.5f(%d),%.5f(%d)\\n",
  N,SA_ITERS,SA_ACC,CHAIN_OK,CHAIN_CALLS,QG_INIT,QG_FIN,QG_EST,100.0*inPref/max(1,N-1),100.0*inTop5/max(1,N-1),
  toPts(F_SEED),toPts(F_SA25),toPts(F_SA50),toPts(F_SA75),toPts(F_SAEND),toPts(F_SPLICE),toPts(F_CHART),toPts(F_MAOM),toPts(F_POLISH),
  OP_BEST[2],OP_BEST[3],OP_BEST[4],OP_BEST[5],OP_BEST[6],OP_BEST[7],OP_BEST[8],
  MAOM_GAIN[0],MAOM_CALLS[0],MAOM_GAIN[1],MAOM_CALLS[1],MAOM_GAIN[2],MAOM_CALLS[2],MAOM_GAIN[3],MAOM_CALLS[3],MAOM_GAIN[4],MAOM_CALLS[4]);
 fputs(buf.c_str(),stdout);''',
    1
)

with open('research/experiments/v29/diag_v27.cpp', 'w') as f:
    f.write(src)
print("Wrote diag_v27.cpp")
