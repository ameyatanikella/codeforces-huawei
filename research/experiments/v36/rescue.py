exec(open('sift.py').read())
rep('  int n=1,last=-1,owner=0,which=0;double high=1e-9,low=-1;', '''  int n=1,last=-1,owner=0,which=0;double high=1e-9,low=-1;
  int needed=-1;
  for(int j=0;j<N;j++)if(e[j]>j||h[j]<j)needed=j;
  if(needed>=0)high=-1e12;''')
rep('     if(c==tail){', '     if(c==tail&&k>=needed){')
rep('     if(score<pass&&n>width*.58&&c!=tail)continue;', '     if(score<pass&&n>width*.58&&c!=tail&&num>width)continue;')
rep('   else low=max(-2.5,prev-.2);','   else {low=-1e4;for(int i=0;i<num;++i)low=max(low,choices[i].d-1.5);}')
rep('  if(fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s),won++;', '  if(fullCost(ans)<=B&&(needed>=0||scoreF(ans)>s.F()+1e-12))s.init(ans),offerBest(s),won++;')
cut('  FILE*f=fopen(argv[1],"r");',' vector<pair<string,vector<int>>>seeds;', '''  FILE*f=fopen(argv[1],"r");if(!f)return 2;
  auto val=[](const State&x){return exp(x.F())*100/U;};
  initQ(12);
  for(double&d:shock){double u=(rng.range(1048576)+.5)/1048576.;d=-log(-log(u));}
  char word[32];int slot;double frac;
  static Stream w;
  while(fscanf(f,"%30s%d%lf",word,&slot,&frac)==3){
   vector<int>q(N);int penalty=0;
   for(int i=0;i<N;i++){
    int &v=q[i];if(fscanf(f,"%d",&v)!=1)return 3;
    penalty+=WindowPenalty::distance(--v,i);
   }
   if(slot<1)continue;
   State st;st.init(q);
   edgePrices(st.invQG);BEST=State();BEST_F=-1e100;
   double t=elapsed(),z=val(st);
   if(!penalty)offerBest(st);
   auto order=repairToward(q);State b;
   if(validOrder(order)){b.init(order);offerBest(b);}
   double base=BEST.p.empty()?0:val(BEST);int old=w.calls,k=0;
   vector<int>first;
   for(;elapsed()<t+TL;){
    w.sweep(st,rng,k++&1,t+TL);
    if(!penalty||validOrder(st.p)){if(first.empty())first=st.p;}
   }
   double v=BEST.p.empty()?0:val(BEST);if(v>0&&!validOrder(BEST.p))abort();
   printf("%d %d %.9f %.9f %.9f %.9f %lld %.6f",slot,penalty,z,base,v,first.empty()?0:100*exp(scoreF(first))/U,w.calls-old,elapsed()-t);
   if(v>0)for(int i:BEST.p)printf(" %d",i+1);
   printf("\\n");
  }
  fclose(f);return 0;
 }
''')
