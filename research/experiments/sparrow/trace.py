from build import *
s=s.replace(' double nextMerge=.625;', ''' int nextTrace=1;
 double nextMerge=.625;''')
s=s.replace('   if(soft&&frac>=reflect', '''   if(frac*20>=nextTrace){
    auto pp=win.total?repairToward(s.p):s.p;
    double raw=100*exp(s.F())/U,repaired=100*exp(scoreF(pp))/U;
    double ref=100*exp(BEST_F)/U;
    int n=0,netover=0;
    for(int i=0;i<N-1;i++){
     int a=s.p[i],b=s.p[i+1];
     n+=BEST.at(BEST.pos[a]+1)==b;
     netover+=find(preferred[a].begin(),preferred[a].end(),b)!=preferred[a].end();
    }
    fprintf(stderr,"%d,%ld,%ld,%.6f,%.6f,%.6f,%.6f,%d,%.6f,%.6f,%.6f,%.5f,%.5f,%.6f,%d,%d,%.2f\\n",nextTrace++,iters,accepted,1./invT/scale,raw,repaired,ref,win.total,pressure*4/scale,price,s.cost*INV_B,s.G/N,s.E/N,flow.nov,n,netover,adj);
   }
   if(soft&&frac>=reflect''')
s=s.replace('  State s=BEST.p.empty()?cur:BEST;', '''  fprintf(stderr,"21,0,0,0,0,0,%.6f,0,0,0,0,0,0,0,0,0,0\\n",100*exp(BEST_F)/U);
  State s=BEST.p.empty()?cur:BEST;''')
(b/'trace.cpp').write_text(s)
