inject(' for(;;iters++){',r'''
 // Run several walks on a common temperature schedule. At the selection
 // point compare their best recent penalized scores, then continue one.
 struct Walker{
  State route;
  WindowPenalty w;
  double best=-1e20,feedback=0.,smooth=-1.,weight=1.;
  int prev[505];
 };
 static Walker runners[6];
 int active=0,count=soft&&N>=80?atoi(envs("NUM","2")):1;
 double split=atof(envs("SPLIT",".6")),join=atof(envs("JOIN",".68"));
 double begin=atof(envs("BEGIN",".0"));
 long quantum=131072;
 bool group=false,done=count<=1;
''')
change('double frac=(t-start)*invDur;fraction=frac;',r'''double frac=(t-start)*invDur;
   if(soft&&count>1){
    if(!done&&!(iters&(quantum-1))&&frac>=begin){
     auto save=[&](Walker&a){
      a.route=s;a.w=win;a.feedback=adj;a.smooth=ema;a.weight=control;
      copy_n(hist,N,a.prev);
     };
     if(!group){
      for(int i=0;i<count;i++)save(runners[i]);
      group=true;
     }else{
      save(runners[active]);
      active=(active+1)%count;
      if(frac>=split){
       active=0;
       for(int i=1;i<count;i++)if(runners[i].best>runners[active].best)active=i;
       done=true;
      }
      auto&a=runners[active];
      s=a.route;win=a.w;adj=a.feedback;ema=a.smooth;control=a.weight;
      copy_n(a.prev,N,hist);last=accepted;feasibleSamples=0;
      high=-1e20;
     }
    }
    if(frac>=begin)frac=frac<split?begin+(join-begin)*(frac-begin)/(split-begin):join+(1-join)*(frac-split)/(1-split);
    if(!done&&group&&frac>=join-.13&&!(iters&1023)){
     auto&x=runners[active];
     x.best=max(x.best,s.F()-pressure*win.total);
    }
   }
   fraction=frac;''')
change('double cutoff=.82;', 'double cutoff=N>=80?atof(envs("CUT",".88")):.82;')
