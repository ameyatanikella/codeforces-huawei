from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('void solve(State&s,double stop,int offset=0){','''void solve(State&s,double stop,int offset=0,WindowPenalty*win=nullptr,double price=1,double pressure=0){
  double slopeCost=price*INV_B;''')
s=s.replace('carry+=w(prior,ref)-s.PO[k]*PIN[ref]*INV_B;', '''carry+=w(prior,ref)-s.PO[k]*PIN[ref]*slopeCost;
   if(win)carry-=pressure*win->D[k];''')
s=s.replace('||lo[z]>k||hi[z]<k)continue;', ''')continue;
     int miss=WindowPenalty::distance(z,k);
     if(miss>(win?8:0))continue;''')
s=s.replace('val-=from.tokens*PIN[z]*INV_B;', '''val-=from.tokens*PIN[z]*slopeCost;
     if(miss)val-=pressure*win->multiplier[z]*miss;''')
s=s.replace('  if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);','''  if(win){
   auto c=fullCost(ans);
   if(c>B)return;
   int total=0,where[505];
   for(int i=0;i<N;i++){
    int u=ans[i];where[u]=i;
    total+=win->multiplier[u]*WindowPenalty::distance(u,i);
   }
   for(int u=0;u<N;u++)for(int v:succ[u])if(where[u]>=where[v])return;
   if(scoreF(ans)-s.F()>(price-1)*(c-s.cost)*INV_B+pressure*(total-win->total)+1e-12){
    s.init(ans);win->init(s);win->total=total;
    for(int i=0;i<N;i++)win->prefix[i+1]=win->prefix[i]+win->D[i];
    if(!total)offerBest(s);
   }
  }else if(validOrder(ans)&&fullCost(ans)<=B&&scoreF(ans)>s.F()+1e-12)s.init(ans),offerBest(s);''')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 double relaxAt=atof(envs("FROM",".42")),relaxStop=atof(envs("TO",".925"));
 double period=atof(envs("PERIOD",".085")),mult=atof(envs("MULT","1"));
 int keep=atoi(envs("KEEP","640")),strategy=atoi(envs("REPLACE","0"));''')
s=s.replace('   if(mainPass&&shortlist&&frac>=nextMerge','''   if(soft&&frac>=relaxAt&&frac<relaxStop&&net.n){
    relaxAt+=period;
    net.solve(s,deadline,max(0,net.n-keep),&win,price,pressure*mult);
    if(strategy&&frac>=nextMerge)nextMerge+=.085;
   }
   if(mainPass&&shortlist&&frac>=nextMerge''')
Path('research/sources/former_names/solver_v65.cpp').write_text(s)
