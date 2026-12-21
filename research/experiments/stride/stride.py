# Combine the v39b search with local aging of failed joins.
inject('static int nextK,stepK;', '''
// Several attempts can open the same link within a single batch.
// Age failures in units of 1024 proposals. A random bypass permits
// retries when the two blocks have changed length or direction.
static int skipped[505][505];
static bool roomy;''')
change('if(d+grant>bump&&precedenceBlock(s,m)){','''if(d+grant*(roomy?.78:1.)>bump&&precedenceBlock(s,m)){
     int x=s.p[m.a],y=s.p[m.c];
     if(roomy&&tick-skipped[x][y]<4&&((rng.s>>23)&7))return;''')
change('++accepted;if(!win.total)offerBest(s);\n     }','++accepted;if(!win.total)offerBest(s);\n     }else if(roomy)skipped[x][y]=tick;')
change('int v=w.delta(s,m,old,no);','''int v=w.delta(s,m,old,[&](int z){
  return roomy&&room-z*pressure<-.4*scal-1.4*extension;
 });''')
change('double nextMerge=.625;', 'double nextMerge=roomy?.785:.625;')
change('nextMerge+=.085;', 'nextMerge+=roomy?.135:.085;')
inject('   if(N>=20&&(iters&16383)==0){', '''   if(roomy){invK=stepK=frac<.52?4:5;nextK=stepK*6;}''')
change('double cutoff=.82;', '''// In wide windows, exact prefix matches are sparse. Preserve
   // more time for reaching a better global ordering there.
   int mobility=0;
   for(int i=0;i<N;++i)mobility+=hi[i]-lo[i];
   roomy=N>=150&&mobility>.22*N*N&&M<3*N;
   double cutoff=roomy?.915:.82;''')
change('if(net.n)net.solve(cur,min(TL*.945,tm+TL*0.05));','if(net.n)net.solve(cur,min(TL*.96,tm+TL*0.05),max(0,net.n-(roomy?2000:3840)));')
