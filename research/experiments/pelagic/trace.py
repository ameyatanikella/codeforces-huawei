from pathlib import Path
s=Path('research/sources/former_names/solver_spinnaker.cpp').read_text()
s=s.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   static int next=1;
   if(frac*20>=next){
    fprintf(stderr,"%d %ld %ld %.7f %.7f %d %.6g %.3g %.4f\\n",next++,iters,accepted,100*exp(BEST_F)/U,100*exp(s.F())/U,win.total,1/invT,price,flow.nov);
   }''')
s=s.replace(' const vector<int>&out=BEST',' fprintf(stderr,"21 0 0 %.7f\\n",100*exp(BEST_F)/U);\n const vector<int>&out=BEST')
Path('bin/pelagic/trace.cpp').write_text(s)
