exec(open('base.py').read())
pre('static int nextK,stepK;', 'static long ct,ctr,ct0,ct1,ct2,ct3,ct4;')
pre(' int old=w.before(m);',' ++ct;') if s.count(' int old=w.before(m);')==1 else None
pre(' oldKey[depth]={s.cost,s.Gi,s.Ei};',' ++ctr;')
pre(' for(;;iters++){',''' int tranche=0;long feas=0,viols=0,lag=0,prevAc=0;
 auto track=[&](){
  if(!mainPass)return;
  double best=100*exp(BEST_F)/U;
  fprintf(stderr,"%d %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %.9f %.9f %.6f %.6f %.6f %.6f\\n",tranche,iters,ct0,ctr,ct1,ct2,ct3,ct4,accepted-prevAc,feas,viols,lag,best,100*exp(s.F())/U,s.G,s.cost*INV_B,s.E,(tranche?invT*scale:0.));
  prevAc=accepted;tranche++;ct0=ct1=ct2=ct3=ct4=ctr=feas=viols=lag=0;
 };
 track();''')
pre('   if(t>deadline)break;\n   double frac=(t-start)*invDur;','''   ++lag;feas+=win.total==0;viols+=win.total;
   if(fraction*10>=tranche)track();''')
pre('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','     ++ct0;')
pre('      ++accepted;if(!win.total)offerBest(s);','      ++ct1;')
pre('    if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){','    ++ct2;')
pre('    if(d+grant>bump&&precedenceBlock(s,m)){','    if(d+grant>bump)++ct3;')
pre('   if(diff==WindowPenalty::forbidden||reject(diff))continue;','   if(diff==WindowPenalty::forbidden||reject(diff))++ct4;')
pre(' closeWindows();\n offerBest(s);',' track();')
put('diag.cpp')
