from pathlib import Path
d=Path('research/experiments/v61')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static double rent;', '''static bool pilot=false,trained=false;
static int votes[505][505],pilots;
static double priorWeight,priorCooling;
static double rent;''')
s=s.replace('  int k=count++;\n  while(k&&key','''  if(trained)value+=priorWeight*votes[u][v];
  int k=count++;
  while(k&&key''')
s=s.replace(' double nextMerge=.625;', ' double nextMerge=pilot?2:.625;')
s=s.replace('if(mainPass&&shortlist)net.save','if(!pilot&&mainPass&&shortlist)net.save')
s=s.replace('double frac=(t-start)*invDur;fraction=frac;', '''double frac=(t-start)*invDur;
   if(trained)frac+=priorCooling*(1.-frac);
   fraction=frac;''')
s=s.replace('   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   if(N>=100&&cur.cost<=B){
    pilots=atoi(envs("PILOTS","3"));
    priorWeight=atof(envs("WEIGHT",".6"));
    priorCooling=atof(envs("COOL",".32"));
    double fraction=atof(envs("BUD",".26"));
    State seed=cur,top=cur;
    pilot=true;
    double start=elapsed();
    for(int j=0;j<pilots;j++){
     double end=start+(TL*fraction-start)*(j+1)/pilots;
     if(elapsed()>=end)break;
     BEST=cur=seed;BEST_F=cur.F();
     anneal(cur,rng,end,.7);
     for(int i=1;i<N;i++)votes[BEST.p[i-1]][BEST.p[i]]++;
     if(BEST_F>top.F())top=BEST;
     flow=Flow{};memory0.seen=0;
     memset(dead,0,sizeof dead);
    }
    pilot=false;trained=true;
    BEST=cur=top;BEST_F=top.F();
    // Recompute candidate links using an empirical prior. Repricing inside
    // the annealer restores the original score, which decides all winners.
    edgePrices(cur.invQG);
    for(int u=0;u<N;u++)for(int v=0;v<N;v++)
     weight[u][v]+=priorWeight*votes[u][v]*(.001+38*cur.invQG);
    makeCandidates();
   }
   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);''')
Path('research/sources/former_names/solver_v61.cpp').write_text(s)
