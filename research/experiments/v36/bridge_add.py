def attachBridge():
    add(' Band(){RNG gen(212733);',inc('cutgap').rstrip())
    add('  Line*x=front,*y=after;', '''  Seal win={1e-12,-1,0,0,0,{}};
  if(firstSweep)fill_n(coverage,m,0);
  if(!firstSweep){
   baseD=0;
   for(int i=0;i<=m;i++){
    baseD+=arcD(job[i?i-1:m].last,job[i].from,rev);
    if(i<m)baseD-=double(po[i])*job[i].p*INV_B;
   }
  }
  leaves[0][0]={Mask{},0,0,job[m].last,Back{}};''')
    rep('    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '''    t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;
    auto &f=leaves[k&1][c.src];
    auto &b0=leaves[(k+1)&1][j];
    b0.taken=f.taken;b0.taken.mark(m-1-i);
    b0.volume=f.volume+z.o;
    b0.tail=z.last;b0.back=route[k][j];
    b0.raw=f.raw+arcD(f.tail,z.from,rev)-double(f.volume)*z.p*INV_B;
    if(firstSweep)dictionary[k][j]=b0;''')
    rep('   swap(x,y);\n  }\n  calls++;', '''   if(firstSweep)coverage[k]=n;
   else if(n&&gap>=0&&(k+batch)%period==0){
    win.value=max(win.value,high);
    visit(y,n,k,rev,win,stop);
   }
   swap(x,y);
  }
  calls++;''')
    rep('  if(best>=0){\n   int ids[M];ids[best]=id0;', '''  bool use=win.n>=0&&win.value>high;
  if(use){best=m-1;high=win.value;}
  if(best>=0){
   int ids[M];ids[best]=id0;''')
    rep('ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}', '''if(use)reconstructD(win,m,ids);
   else{ids[best]=id0;ix=owner;for(int k=best-1;k>=0;k--){auto z=route[k][ix];ids[k]=z.job;ix=z.father;}}''')
    rep('   if(!validOrder(p))return;\n   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;', r'''   if(inspect){
    if(!validOrder(p))abort();
    double G,E;fullGE(p,G,E);
    double q=(G-s.G)*s.invQG-.002*(E-s.E)-(fullCost(p)-s.cost)*INV_B;
    if(abs(q-high*unit)>1.e-8){fprintf(stderr,"check %d %d %.12g %.12g\n",rev,use,q,high*unit);abort();}
   }
   if(!validOrder(p))return;
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++,accepted+=use;''')
    rep('   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);', '''   int was=won;firstSweep=1;bool way=dr==2?rng.range(2):dr;
   batch=rng.range(period);scan(s,rng,l,l+a,way,stop);
   if(won==was&&elapsed()<stop){
    firstSweep=0;scan(s,rng,l,l+a,!way,stop);
   }''')
    rep('w.calls,w.objects,w.length,w.joined,w.won','w.calls,w.pairs,w.admit,w.accepted,w.won')
