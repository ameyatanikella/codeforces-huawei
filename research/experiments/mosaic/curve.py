exec((d/'chronos.py').read_text())
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 vector<uint32_t> orig;
 State saveBest;
 double strength=atof(envs("WARP",".042")),until=atof(envs("UNTIL",".42"));
 int left=0;
 if(soft&&strength!=0){
  orig=SR;saveBest=BEST;
  left=4;
 }
 auto update=[&](int phase){
  if(phase){
   double unit=strength*timetable.scale*phase*.25/.000002;
   for(int i=0;i<N;i++)for(int j=0;j<N;j++){
    int off=150-int(clamp(unit*timetable.hint[i][j],-150.,150.));
    SR[i*N+j]=orig[i*N+j]+(uint32_t(off)<<17);
   }
  }else SR.swap(orig);
  initQ(shortlist);
  s.init(s.p);
  if(!phase){
   State other=BEST;
   BEST=saveBest;BEST_F=BEST.F();
   other.init(other.p);offerBest(other);
  }else{
   BEST.init(BEST.p);BEST_F=BEST.F();
  }
  if(!win.total)offerBest(s);
 };
 if(left)update(left);
''')
s=s.replace('   if(soft&&dual.mode','''   if(left&&frac>=until*(5-left)*.25)update(--left);
   if(soft&&dual.mode''')
s=s.replace(' closeWindows();\n offerBest(s);',' if(left)update(0);\n closeWindows();\n offerBest(s);')
