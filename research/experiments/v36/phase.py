exec(open('counter.py').read())
# An intervention in the existing anneal clock, leaving the move kernel unchanged.
add(' offerBest(s);\n long accepted=0,iters=0;', ''' double refClock=start,portion=0.,midValue=0.;
 long long pIter=-1,pPass=0,pCalls=0,pHit=0,pCount=0;bool resolved=false;
 const double push=atof(envs("SHIFT",".140")),fixed=atof(envs("CLOCK0","0"));
 const int shape=atoi(envs("SHAPE","1"));''')
rep('   double frac=(t-start)*invDur;fraction=frac;',r'''   double frac=portion+(t-refClock)*invDur;fraction=frac;
   if(mainPass&&shortlist&&frac>=.40&&!resolved){
    if(pIter<0){pIter=iters;pPass=accepted;pCalls=cc;pHit=hit;}
    if(!(iters&16383)){midValue+=s.F()/scale;++pCount;}
    if(frac>=.56&&pIter+8192<=iters&&cc>pCalls){
     double a=double(accepted-pPass)/(iters-pIter),b=double(hit-pHit)/(cc-pCalls);
     double f=pCount?midValue/pCount:s.F()/scale;
     double pos=26.*a+6.*b-1.85;
     if(shape==2)pos=43.*a-1.32;
     if(shape==3)pos=18.7*a+5.15*b-.00020*f-.62;
     double pct=clamp(.788+push*clamp(pos,-1.,1.)+fixed,.628,.928);
     double before=deadline;
     if(pct!=.788){
      deadline=before*(pct/.788);
      if(deadline<=t){deadline=before;pct=.788;}
      else{refClock=t;invDur=(1.-frac)/(deadline-t);}
     }
     portion=pct==.788?0.:frac;
     resolved=true;
     if(abs(portion+(deadline-refClock)*invDur-1.)>1.e-6)abort();
     fprintf(stderr,"PHASE %.6g %.6g %.6g %.6g %.6g %.6g %.6g %.6g\n",a,b,f,pos,pct,before,deadline,frac);
    }
   }''')
