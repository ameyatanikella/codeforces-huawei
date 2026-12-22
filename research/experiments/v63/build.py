from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static double rent;','static double rent;')
s=s.replace('const double curve=',''' const double horizon=atof(envs("HORIZON",".67")),bar=atof(envs("BAR",".22")),chill=atof(envs("CHILL",".32"));
 const double curve=''')
s=s.replace('   if(soft&&dual.mode', '''   // Decouple the descent from the wall clock. Spend a separate epoch
   // in a low-temperature basin with an evolving hard window frontier.
   double epoch=clamp((frac-horizon)/(1-horizon),0.,1.);
   frac=fraction=frac<horizon?.82*frac/horizon:.82+.18*epoch;
   if(soft&&dual.mode''')
s=s.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));', '''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(epoch>0){
    double wave=epoch*5-floor(epoch*5);
    invT/=chill+(1-chill)*pow(1-wave,3)*(1-epoch);
    pressure*=1.+epoch*bar;
   }''')
s=s.replace('static constexpr int forbidden=1000000;', 'static constexpr int forbidden=1000000;')
s=s.replace('    w.apply(cur,rng,TL*.98);','    w.width=atoi(envs("BW","128"));w.apply(cur,rng,TL*.98);')
s=s.replace('   if(soft){\n    double u=frac/stopsoft;', '   if(soft){\n    double u=frac/stopsoft;')
s=s.replace('   double cutoff=.82;', '   double cutoff=atof(envs("CUT",".84"));')
Path('research/sources/former_names/solver_v63.cpp').write_text(s)
