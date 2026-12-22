from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static State BEST;', 'static double anchorQ;\nstatic State BEST;')
s=s.replace(' double f=s.F();\n if(f>BEST_F){',' double f=U?log(max(1.e-12,anchorQ+s.G))-s.cost*INV_B-.002*s.E:s.F();\n if(f>BEST_F){')
s=s.replace(' U=Qsum+100.0*(N-1);',' anchorQ=Qsum;U=Qsum+100.0*(N-1);')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 const double amp=atof(envs("AMP",".13")),cycles=atof(envs("CYC","4")),finish=atof(envs("END",".86"));
 double nextPrice=.08;
 auto priceQuality=[&](double ratio){
  Qsum=max(anchorQ*.05,(anchorQ+s.G)/ratio-s.G);
  s.syncGE();
  if(!BEST.p.empty())BEST.syncGE();
 };''')
s=s.replace('   if(soft&&dual.mode','''   if(soft&&frac>=nextPrice){
    double step=clamp((frac-.08)/(finish-.08),0.,1.);
    double wave=cycles==0?1:sin(6.28318530718*cycles*step);
    priceQuality(1+amp*(1-step*step)*wave);
    nextPrice=step>=1?2:min(finish,frac+.003);
   }
   if(soft&&dual.mode''')
s=s.replace('BEST_F-s.F()+pressure*win.total','BEST.F()-s.F()+pressure*win.total')
s=s.replace('\n closeWindows();\n offerBest(s);','\n priceQuality(1);Qsum=anchorQ;s.syncGE();if(!BEST.p.empty())BEST.syncGE();\n closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_v72.cpp').write_text(s)
