# Raise the soft wall *before* the deadline for jobs with two or more
# legal starts. Decrease it gradually, so a legal crossing can use slack
# from unrelated ongoing changes in the same portion of the route.
sub('struct WindowPenalty{','''static short cushion[505];
struct WindowPenalty{''')
sub('  LOK[k]=lo[v]-k;\n  HIK[k]=k-hi[v];','''  LOK[k]=lo[v]-k+cushion[v];
  HIK[k]=k-hi[v]+cushion[v];''')
sub('  D[k]=weight[k]*distance(v,k);','  D[k]=weight[k]*max({0,int(LOK[k]),int(HIK[k])});')
sub('int x=s.p[a],y=s.p[c],u=distance(x,c),v=distance(y,a);','int x=s.p[a],y=s.p[c],u=max({0,lo[x]-c+cushion[x],c-hi[x]+cushion[x]}),v=max({0,lo[y]-a+cushion[y],a-hi[y]+cushion[y]});')
sub('w.LOK[k]=z.e-k,h=w.HIK[k]=k-z.l','w.LOK[k]=z.e-k+cushion[v],h=w.HIK[k]=k-z.l+cushion[v]')
sub(' double nextMerge=.625;', ''' double nextMerge=.625;
 int maxPad=atoi(envs("PAD","2")),lastPad=0,style=atoi(envs("STYLE","0"));
 double vanish=atof(envs("UNTIL",".55"));
 auto pad=[&](int x){
  if(x==lastPad)return;
  for(int i=0;i<N;i++){
   int span=hi[i]-lo[i];
   cushion[i]=span>8*abs(x)&&hi[i]-lo[i]<N-1?x:0;
   if(style==1)cushion[i]=max(-6,min(5,x+0));
  }
  win.init(s);win.total=0;
  for(int k=0;k<N;k++)win.prefix[k+1]=win.total+=win.D[k];
  lastPad=x;
 };''')
sub('   if(soft&&dual.mode','''   if(soft&&!win.freeAll)pad(frac<vanish?int(copysign(ceil(abs(maxPad)*(1.-frac/vanish)),maxPad)):0);
   if(soft&&dual.mode''')
# Negative padding may temporarily admit illegal routes. Never accept an answer on that basis.
sub('static short cushion[505];','')
sub('static void offerBest(const State&s){','''static short cushion[505];
static bool floating=false;
static void offerBest(const State&s){''')
s=s.replace(' if(f>BEST_F){',' if(f>BEST_F&&(!floating||validOrder(s.p))){',1)
sub('  lastPad=x;','  lastPad=x;floating=x!=0;')
sub('   if(mainPass&&shortlist&&frac>=nextMerge', '   if(!floating&&mainPass&&shortlist&&frac>=nextMerge')
sub(' closeWindows();\n offerBest(s);',' if(soft)pad(0);\n closeWindows();\n if(validOrder(s.p))offerBest(s);')
# lift also scores distances itself. Disable while shifted. No other
# proposal may change win.total by an estimate.
sub('if(!m.type&&int(rng.s>>50&15)<liftR','if(!floating&&!m.type&&int(rng.s>>50&15)<liftR')
