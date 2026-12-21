exec(open('rapid.py').read())
a=s.index('// A beam over arbitrary ordered')
b=s.index('static void polish',a)
cl=s[a:b];s=s[:a]+s[b:]
add('static State stash',cl)
rep(' double value[M][M],share[M],prior[M],slope,unit;', ''' double value[M][M],share[M],prior[M],slope,unit;
 double predCost=1.,bruise=0,penalty[M][M];int*weights=nullptr;
 int budget=atoi(envs("DENS","220"));
 int mw=atoi(envs("MW","136")),ml=atoi(envs("ML","72"));
 int trigger=0,repaired=0;''')
rep('z.len=b-a;z.early=rev?r-high-z.len:low-l;z.late=rev?r-low-z.len:high-l;','''z.len=b-a;z.early=rev?r-high-z.len:low-l;z.late=rev?r-low-z.len:high-l;
   if(weights){
    for(int j=0;j<r-l;j++)penalty[i][j]=weights[s.p[a]]*bruise*(max({0,z.early-j,j-z.late})-WindowPenalty::distance(s.p[a],a));
    z.early-=8;z.late+=8;
   }''')
rep('double d=t.value+value[v][i]-C*INV_B;', 'double d=t.value+value[v][i]-C*INV_B*predCost-penalty[i][at];')
rep('   if(!validOrder(p))abort();\n   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;', '''   ll cc=fullCost(p);if(cc>B)return;
   double dv=scoreF(p)-s.F()-(predCost-1)*(cc-s.cost)*INV_B;
   if(weights){
    int delta=0;
    for(int j=l;j<r;j++){
     int u=p[j];delta+=weights[u]*(WindowPenalty::distance(u,j)-WindowPenalty::distance(u,s.pos[u]));
    }
    dv-=bruise*delta;
   }else if(!validOrder(p))abort();
   if(dv>1.e-12){
    s.init(p);won++;
    if(!weights||validOrder(p))offerBest(s);
   }''')
rep('    static Band w;double now=BEST_F;', '    static Band w;double now=BEST_F;')
add(' for(;;iters++){',''' static Band engine;
 double since=start,saved=0,beg=atof(envs("BEG",".38")),end=atof(envs("END",".94"));
 engine.width=engine.mw;engine.group=1;
 const double focusWin=atof(envs("FOCUS",".28"));''')
add('   if(adapt&&iters&&(iters&8191)==0){','''   if(soft&&frac>=beg&&frac<end&&(iters&2047)==0){
    if(engine.trigger==0)since=t;
    if((t-since)*engine.budget*.001>=saved){
     engine.trigger++;
     int len=min({126,N,engine.ml/2+rng.range(engine.ml)}),center=rng.range(N);
     if(win.total&&rng.uni()<focusWin){
      int z=rng.range(win.total)+1;
      center=lower_bound(win.prefix,win.prefix+N+1,z)-win.prefix-1;
     }
     int l=clamp(center-rng.range(len),0,N-len);
     engine.predCost=price;engine.bruise=pressure;engine.weights=win.multiplier;
     ll before=engine.won;
     engine.scan(s,rng,l,l+len,rng.range(2),deadline);
     if(engine.won>before){
      win.init(s);
      for(int k=0;k<N;k++)win.prefix[k+1]=win.prefix[k]+win.D[k];
      win.total=win.prefix[N];if(!win.total)engine.repaired++;
     }
     saved+=elapsed()-t;
    }
   }
''')
rep(' BADN=0;\n}', ''' if(mainPass&&shortlist)fprintf(stderr,"EVENT %d %lld %d %.4f\\n",engine.trigger,engine.won,engine.repaired,saved);
 BADN=0;
}''')
