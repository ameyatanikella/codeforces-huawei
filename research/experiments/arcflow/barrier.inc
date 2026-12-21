 // Replace hard precedence checks temporarily by moving separating cuts.
 struct Sep{int u,v;};
 vector<Sep> dep;
 vector<vector<int>> pred0,succ0;
 vector<int>lo0,hi0;
 int broken=0,events=0;
 bool softened=false,done=false;
 double nextSep=atof(envs("BEGIN",".04")),endSep=atof(envs("END",".55"));
 int cadence=atoi(envs("CAD","4096")),limit=atoi(envs("NEAR","505"));
 auto reindex=[&](){
  for(int u=0;u<N;u++){data0[u].e=lo[u];data0[u].l=hi[u];}
  win.init(s);win.freeAll=false;
  for(int k=0;k<N;k++)win.prefix[k+1]=win.prefix[k]+win.D[k];
  win.total=win.prefix[N];
 };
 auto separate=[&](){
  if(!softened){
   pred0=pred;succ0=succ;lo0=lo;hi0=hi;softened=true;
   for(int u=0;u<N;u++)pred[u].clear();
   for(int u=0;u<N;u++){
    succ[u].clear();
    for(int v:succ0[u]){
     if(s.pos[v]-s.pos[u]<=limit)dep.push_back({u,v});
     else succ[u].push_back(v),pred[v].push_back(u);
    }
   }
  }
  lo=lo0;hi=hi0;
  int errs=0;
  for(auto e:dep){
   int a=s.pos[e.u],b=s.pos[e.v],k=(a+b-1)/2;
   hi[e.u]=min(hi[e.u],k);lo[e.v]=max(lo[e.v],k+1);
   errs+=b<a;
  }
  broken+=errs;events++;
  reindex();
 };
 auto reunite=[&](){
  if(!softened)return;
  softened=false;done=true;
  swap(pred,pred0);swap(succ,succ0);swap(lo,lo0);swap(hi,hi0);
  bool invalid=false;
  for(auto e:dep)if(s.pos[e.u]>s.pos[e.v]){invalid=true;break;}
  if(invalid){
   auto p=repairToward(s.p);
   if(validOrder(p)&&fullCost(p)<=B)s.init(p);
   else s=BEST;
  }
  if(getenv("TRACESEP"))fprintf(stderr,"events %d crossings %d repair %d\n",events,broken,invalid);
  reindex();
 };
