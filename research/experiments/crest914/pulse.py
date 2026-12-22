from pathlib import Path
s=Path('research/sources/former_names/solver_undertow.cpp').read_text()
s=s.replace(' double reflect=.45;', ''' double reflect=.45;
 int mode0=atoi(envs("MODE","1"));
 int cycles=mode0==1?5:mode0==2?9:4;
 double onset=mode0==3?.42:.57;
 int epoch=-1;''')
s=s.replace('fraction=frac;', '''fraction=frac;
   double phase=max(0.,(frac-onset)/(1.-onset)*cycles);
   double age=phase-int(phase);
   if(soft&&frac>=onset){
    if(epoch!=int(phase)){
     clearWave();
     if(epoch>=0&&!BEST.p.empty()&&BEST_F>=s.F()-pressure*win.total-4/invT){
      s=BEST;win.init(s);win.total=0;high=-1e20;
     }
     epoch=int(phase);
     control=1.;ema=-1.;
     adj=clamp(adj+.41,-1.5,.5);
    }
   }''')
s=s.replace('double u=frac/stopsoft;', '''double u=frac/stopsoft;
    if(frac>=onset&&frac<stopsoft)u=min(.999,.63+.48*age);''')
s=s.replace('double target=factor*', '''double x=mainPass&&shortlist&&frac>=onset?min(1.32,.51+.87*age+.14*(frac-onset)):frac;
    double target=factor*''').replace('pow(decay,frac*','pow(decay,x*')
s=s.replace('if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/(onset+.028));')
s=s.replace('    wave=frac+.036;','    wave=frac+.036;').replace('frac<.925&&','frac<onset&&')
s=s.replace('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&frac>onset&&age>.78)invT*=1+3*(age-.78);''')
Path('bin/crest914/pulse.cpp').write_text(s)
