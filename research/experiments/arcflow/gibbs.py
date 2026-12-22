from pathlib import Path
d=Path('research/experiments/arcflow')
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
a=(d/'tile.inc').read_text().replace('145,56,22,10','32,11,6,5')
a=a.replace('int run(State&s,double stop,int pieces=4){','''int charge[65][505];
 int run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,double stop,int pieces){
  // Sum all prefix weights. One weighted reservoir sample per
  // state suffices to draw the final route in a single traceback.
  double temp=1./invT;
  auto add=[&](double &z,double g){
   if(g-z < -21*temp)return false;
   if(g-z > 21*temp){z=g;return true;}
   double p=exp((g-z)*invT);
   z+=temp*log1p(p);
   return r.uni()*(1+p)<p;
  };
  int span=maxLen[2];
  for(int d=-span;d<=span;d++){
   int *p=charge[d+32];p[0]=0;
   for(int k=0;k<N;k++)p[k+1]=p[k]+w.multiplier[s.p[k]]*WindowPenalty::distance(s.p[k],k+d)-w.D[k];
  }''')
a=a.replace('b<N;b++){\n    int u','b<min(N,a+span);b++){\n    int u').replace('left[a][b+1]=llow;right[a][b+1]=high;', 'left[a][b+1]=llow-8;right[a][b+1]=high+8;')
a=a.replace('int ref[N+1];','int ref[506];')
a=a.replace('if(candidate>z)z=candidate,source[a]=v;', 'if(add(z,candidate))source[a]=v;')
a=a.replace('   if(join[st]>best)best=join[st],end=st,last=source[st];','')
a=a.replace('       money+=', '       auto row=charge[at-a+32];gain-=pressure*(row[b]-row[a]);\n       money+=')
a=a.replace('gain-=money*INV_B;', 'gain-=price*money*INV_B;').replace('if(gain<=target.value)continue;','if(gain-target.value < -21*temp)continue;')
a=a.replace('target.value=gain;', 'if(!add(target.value,gain))continue;')
a=a.replace('if(to==N&&gain>best)best=gain,end=N,last=tail;', '')
a=a.replace('  if(end==0)return 0;', '''  best=-1e30;
  for(int i=max(N-maxSpan,0);i<N;i++)if(dp[N][i].value>-1e9&&add(best,dp[N][i].value))end=N,last=i;
  if(!end)return 0;''')
a=a.replace('  if(!validOrder(q))abort();','')
a=a.replace('  if(fullCost(q)<=B&&scoreF(q)>s.F()+1e-13){s.init(q);offerBest(s);return swaps;}', '''  if(swaps&&fullCost(q)<=B){
   s.init(q);w.init(s);
   for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
   w.total=w.prefix[N];
   if(!w.total){if(!validOrder(s.p))abort();offerBest(s);}
   return swaps;
  }''')
s=s.replace('static void anneal(',a+'\nstatic void anneal(')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 static Tiling tile;
 double step=atof(envs("SAMPLE",".045")),nextDraw=atof(envs("DRAW",".3")),boost=atof(envs("HEAT","1.15")),used=0;
 int calls=0,hits=0,pieces=atoi(envs("ORDER","3"));
 RNG roll(59951);''')
s=s.replace('   if(soft&&dual.mode', '''   if(soft&&frac>=nextDraw&&frac<.96&&used*invDur<.043){
    nextDraw=frac+step;
    hits+=tile.run(s,win,roll,invT/boost,price,pressure,deadline,pieces);
    calls++;used+=elapsed()-t;
   }
   if(soft&&dual.mode''')
s=s.replace('\n closeWindows();\n offerBest(s);','\n if(getenv("TRACEG"))fprintf(stderr,"cost %.6f calls %d changes %d\\n",used,calls,hits);\n closeWindows();\n offerBest(s);')
Path('research/sources/former_names/solver_gibbs.cpp').write_text(s)
