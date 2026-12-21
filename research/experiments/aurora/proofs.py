# Verification hooks for budget fallback, clock guards and orientations.
inject('struct Trellis{','static int countFlip=0,overBeam=0,overNet=0,limited=0,windowCalls=0,npolish=0,ntrellis=0,nband=0;')
change('  copy_n(s.p.data(),N,p[n]);int r=n+1-offset;', '  ++ntrellis;copy_n(s.p.data(),N,p[n]);int r=n+1-offset;')
change('else if(price<2.5&&elapsed()<stop)solve(s,stop,offset,price==1.?1.5:2.5);','else if(price<2.5&&elapsed()<stop)++overNet,solve(s,stop,offset,price==1.?1.5:2.5);')
change('   if(fullCost(p)>B)costPrice=', '   if(fullCost(p)>B)++overBeam,costPrice=')
change('  prepare(s,rng,l,r,rev);','  ++nband;prepare(s,rng,l,r,rev);')
change('   if(nxtL.size()>MAX_ST){','   if(nxtL.size()>MAX_ST){++limited;')
change(' if(n<2||elapsed()>=stop||Qsum+s.G<=0.)return;', ' if(n<2||elapsed()>=stop||Qsum+s.G<=0.)return;\n ++windowCalls;')
change(' vector<int>firstSucc(N),lastPred(N);',' if(deadline>elapsed())++npolish;\n vector<int>firstSucc(N),lastPred(N);')
change(' mirrored=!mirrored;', ''' ++countFlip;auto oldM=memory0;
 int c[505];copy_n(coalFwd,N,c);
 mirrored=!mirrored;''')
change(' refreshValues(s);refreshBad(s);',''' refreshValues(s);refreshBad(s);
 State a;a.init(s.p);
 if(a.cost!=s.cost||a.Gi!=s.Gi||a.Ei!=s.Ei||a.PO!=s.PO||a.PP!=s.PP||a.pos!=s.pos||w.prefix[N]!=w.total)abort();
 if(!BEST.p.empty()&&(fabs(scoreF(BEST.p)-BEST_F)>1e-10||!validOrder(BEST.p)||fullCost(BEST.p)>B))abort();
 for(int x=0;x<N;x++){
  if(c[x]!=coalBwd[x])abort();
  for(int y=0;y<N;y++)if(memory0.strength(x,y)!=oldM.strength(y,x))abort();
 }''')
inject(' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;',r''' fprintf(stderr,"%.6f %d %d %d %d %d %d %d %d\n",elapsed(),countFlip,ntrellis,nband,windowCalls,npolish,overNet,overBeam,limited);''')
