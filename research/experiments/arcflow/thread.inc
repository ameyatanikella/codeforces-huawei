struct ThreadDP{
 int slot[506],node[506],last[506],next[506],m,conn[506],mx[506],mn[506];
 ll tok[506],pin[506],pre[506],post[506];
 double A[506][506],base[506],slope;
 int lim=atoi(envs("LIM","12"));
 long long tests=0,valid=0,improved=0;
 double val(int x,int y) const {
  if(x<0||y<0)return 0;
  auto z=junction[x][y];return (z&524287)*slope-2e-6*(z>>19);
 }
 bool run(State&s,RNG&r,int mode){
  slope=s.invQG*.001;
  int fixed[505]={};
  int radius=r.range(4);
  int gap=r.range(max(N-1,1))+1;
  double chance=.05+r.uni()*.65;
  for(int i=0;i<N;i++){
   int v=s.p[i];
   if(mode==0)fixed[i]=min(i-lo[v],hi[v]-i)<=radius;
   if(mode==1&&r.uni()<chance*.18){
    int e=min(N,i+1+r.range(14));fill(fixed+i,fixed+e,1);
   }
   if(mode==2&&r.uni()<chance)fixed[i]=1;
   if(mode==3&&i==gap)fill(fixed+i,fixed+min(N,i+1+r.range(max(1,N/3))),1);
   if(mode==4&&r.uni()<.5&&min(i-lo[v],hi[v]-i)<3){
    int x=i,y=i;
    while(x&&x>i-6&&val(s.p[x-1],s.p[x])>0) --x;
    while(y+1<N&&y<i+6&&val(s.p[y],s.p[y+1])>0) ++y;
    fill(fixed+x,fixed+y+1,1);
   }
  }
  m=0;tok[0]=pin[0]=0;
  for(int i=0;i<N;i++)if(!fixed[i]){
   int u=s.p[i];slot[m]=i;node[m]=u;
   pre[m]=s.PO[i]-tok[m];post[m]=s.PP[i]-pin[m];
   tok[m+1]=tok[m]+O[u];pin[m+1]=pin[m]+PIN[u];
   last[m]=i&&fixed[i-1]?s.p[i-1]:-1;
   next[m]=i+1<N&&fixed[i+1]?s.p[i+1]:-1;
   conn[m]=i&&!fixed[i-1];
   mn[m]=lo[u];mx[m]=hi[u];
   for(int v:pred[u])if(fixed[s.pos[v]])mn[m]=max(mn[m],s.pos[v]+1);
   for(int v:succ[u])if(fixed[s.pos[v]])mx[m]=min(mx[m],s.pos[v]-1);
   ++m;
  }
  if(m<2||m==N)return false;
  node[m]=-1;conn[m]=0;
  for(int i=0;i<m;i++)base[i]=i?val(node[i-1],node[i]):0;
  base[m]=0;
  auto edge=[&](int i,int j){
   return val(last[j],node[i])+val(node[i],next[j])+conn[j]*base[i]-
     (pre[j]*PIN[node[i]]-post[j]*O[node[i]])*INV_B;
  };
  for(int i=0;i<m;i++){
   double v=edge(i,i);
   for(int j=0;j<m;j++)A[i+1][j+1]=A[i][j]+edge(i,j)-v;
  }
  double best=1.e-11;vector<int>ans;
  for(int b=1;b<m;b++){
   int end=m;
   for(int a=b-1;a>=0;a--){
    int x=b-a;
    while(end>b&&slot[end-x]>mx[a])--end;
    if(end<=b)break;
    int hi=x>lim?min(end,b+lim):end;
    ll l=tok[b]-tok[a],p=pin[b]-pin[a];
    double h=conn[a]*(val(a?node[a-1]:-1,node[b])-base[b])-A[b][a];
    for(int c=b+1;c<=hi;c++){
     if(slot[c-1-x]<mn[c-1])break;
     ++tests;
     if(slot[c-1]-slot[a]==c-a-1)continue;
     double d=h+A[c][c-x]+A[b][c]-A[a][c-x]+conn[c-x]*(val(node[c-1],node[a])-base[a])
       +conn[c]*(val(node[b-1],node[c])-base[c])-((tok[c]-tok[b])*p-(pin[c]-pin[b])*l)*INV_B;
     if(d<=best)continue;
     auto y=s.p;
     for(int i=b;i<c;i++)y[slot[i-x]]=node[i];
     for(int i=a;i<b;i++)y[slot[i+c-b]]=node[i];
     if(validOrder(y)&&fullCost(y)<=B){
      ++valid;
      double exact=scoreF(y)-s.F();
      ll g,e;fullGEi(y,g,e);
      double check=(g-s.Gi)*slope-(e-s.Ei)*2e-6-(fullCost(y)-s.cost)*INV_B;
      if(abs(check-d)>1.e-9)abort();
      if(exact>best)best=exact,ans=std::move(y);
     }
    }
   }
  }
  if(ans.empty())return false;
  s.init(ans);offerBest(s);improved++;return true;
 }
};
