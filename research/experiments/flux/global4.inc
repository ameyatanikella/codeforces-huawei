Plan planOf(const V&p){
 Plan r;
 r.next[n]=p.front();
 for(int k=0;k<n;k++)r.next[p[k]]=k+1<n?p[k+1]:n,r.rank[p[k]]=k;
 r.rank[n]=n;
 return r;
}
V smithStart(double jitter){
 Plan d;d.next.fill(n);
 V u(n);iota(u.begin(),u.end(),0);
 double x[M];
 for(int j:u)x[j]=pin[j]/(len[j]+.01)*(1+jitter*dice.u());
 sort(u.begin(),u.end(),[&](int a,int b){return x[a]>x[b];});
 for(int k=0;k<n;k++)d.rank[u[k]]=k;
 return decode(d,40.,0.,0.,0.);
}
double groupDiff(const V&a,const V&b){
 auto x=planOf(a),y=planOf(b);
 int gap=0;
 for(int i=0;i<=n;i++)gap+=x.next[i]!=y.next[i];
 return gap;
}
struct Pool{
 struct Item{V p;double y;};
 vector<Item> pop;
 int maxSize=integer("PARENTS",6),generated=0,children=0,admitted=0,repairs=0;
 double worstTime=0,initial=-1e12;
 bool add(const V&p){
  double y=objective(p);
  if(y<-1.e10)return false;
  int closest=-1;double gap=n+3;
  for(int i=0;i<int(pop.size());i++){
   double d=groupDiff(pop[i].p,p);
   if(d<gap)gap=d,closest=i;
  }
  if(closest>=0&&gap<.12*n){
   if(pop[closest].y>=y)return false;
   pop.erase(pop.begin()+closest);
  }else if(int(pop.size())>=maxSize){
   if(y<=pop.back().y)return false;
   if(closest>0&&y>pop[closest].y&&gap<.42*n)pop.erase(pop.begin()+closest);
   else pop.pop_back();
  }
  pop.push_back({p,y});sort(pop.begin(),pop.end(),[](auto&a,auto&b){return a.y>b.y;});
  offer(p);return true;
 }
 // Choose alternating cycles in the bipartite successor matching. The new
 // assignment can contain subtours. Connect them by trading two destinations.
 Plan eax(const V&a,const V&b){
  Plan h=planOf(a),q=planOf(b);A back,seen={},group;
  for(int u=0;u<=n;u++)back[h.next[u]]=u;
  int groups=0;
  for(int u=0;u<=n;u++)if(!seen[u]&&h.next[u]!=q.next[u]){
   int v=u;
   do{seen[v]=1;group[v]=groups;v=back[q.next[v]];}while(v!=u);
   groups++;
  }
  if(groups){
   A flip;int t=0;
   for(int i=0;i<groups;i++)t+=flip[i]=dice(2);
   if(!t)flip[dice(groups)]=1;
   if(t==groups&&groups>1)flip[dice(groups)]=0;
   for(int u=0;u<=n;u++)if(seen[u]&&flip[group[u]])h.next[u]=q.next[u];
  }
  int v=n;
  seen.fill(0);
  do{seen[v]=1;v=h.next[v];}while(v!=n);
  for(int k=0;k<n;k++)if(!seen[k]){
   int best=-1,other=-1;
   double value=-1.e50;
   int u=k;
   do{
    int s=h.next[u];
    for(int i=0;i<=n;i++)if(seen[i]){
     int j=h.next[i];
     double z=utility[i][s]+utility[u][j]-utility[i][j]-utility[u][s]-.0015*abs(h.rank[i]-h.rank[u])+.1*dice.u();
     if(i<n&&s<n&&!nearList.active[i][s])z-=2;
     if(j<n&&!nearList.active[u][j])z-=2;
     if(z>value)value=z,best=u,other=i;
    }
    u=s;
   }while(u!=k);
   do{seen[u]=1;u=h.next[u];}while(u!=k);
   swap(h.next[best],h.next[other]);repairs++;
  }
  int i=h.next[n];
  for(int k=0;k<n;k++){h.rank[i]=(h.rank[i]+q.rank[i]+k)/3;i=h.next[i];}
  return h;
 }
 // Follow a topological path from a to b by inserting the next missing
 // donor prefix. Evaluate interior states and project the best into windows.
 V link(const V&a,const V&b){
  V curr=a,ans;int l=n/8+(n>12?dice(n/4):0),r=n-1-l/2;
  double optimum=-1e100;
  for(int i=0;i<=r;i++){
   if(curr[i]==b[i])continue;
   auto j=find(curr.begin()+i,curr.end(),b[i]);
   rotate(curr.begin()+i,j,j+1);
   if(i<l||dice(5)>0)continue;
   int loss=0;
   for(int k=i+1;k<n;k++){
    int x=curr[k];
    loss+=max(0,max(low[x]-k,k-high[x]));
   }
   double f=objective(curr,false)-unit*(.08*loss+.2*dice.u());
   if(f>optimum)optimum=f,ans=curr;
  }
  if(ans.empty())ans=curr;
  if(objective(ans)>-1.e10)return ans;
  auto x=planOf(ans);
  return decode(x,5,.25,0,0);
 }
 void run(double stop,const V&fallback){
  census.setup(min(stop,sec()+.2));
  int want=integer("PARENTS",6);double per=min(.179,realvar("PARENT",.129));
  double stage=max(0.,stop-sec())*.52;
  for(int i=0;i<want&&sec()<stop;i++){
   double t=sec();
   Plan h;
   auto p=census.pack(i,h);
   if(p.empty()||objective(p)<-1e10){p=fallback;h=planOf(p);}
   if(getenv("LOG"))fprintf(stderr,"seed %d %.6f ",i,points(objective(p)));
   auto u=engine.search(p,h.next,min(stop,t+min(per,stage/want)));
   if(getenv("LOG"))fprintf(stderr,"parent %.6f\n",points(objective(u)));
   add(u);worstTime=max(worstTime,sec()-t);generated++;
  }
  if(pop.empty()){add(fallback);if(pop.empty())return;}
  if(sec()+.025<stop){archive.apply(min(stop,sec()+.025));if(!winner.empty())add(winner);}
  initial=record;
  double duration=realvar("CHILD",.064);
  int style=integer("CROSS",2);
  while(sec()+.004<stop){
   int count=pop.size();
   int i=min(dice(count),dice(count)),j=dice(count);
   if(i==j)j=(j+1)%count;
   auto &a=pop[i].p,&b=pop[j].p;
   V p;
   Plan h;
   if(style==1||(style==2&&children%2)){
    p=link(a,b);h=planOf(b);
   }else{
    h=eax(a,b);
    p=decode(h,.028+.06*dice.u(),.55+.8*dice.u(),.09,.4,&a);
   }
   if(p.empty())p=a;
   double t=sec();
   auto u=engine.search(p,h.next,min(stop,t+duration),.65);
   if(!winner.empty()&&children%4==2&&sec()+.023<stop){
    auto focused=engine.search(winner,planOf(winner).next,min(stop,sec()+.022),.64);
    add(focused);
   }
   admitted+=add(u);children++;
   if(children%8==0&&archive.count&&sec()+.04<stop){
    archive.apply(min(stop,sec()+.025));if(!winner.empty())add(winner);
   }
  }
 }
} pool;
struct Destroy{
 int passes=0,accepted=0;double solverTime=0,initial=-1.e12;
 void run(double stop,const V&fallback){
  Plan h;
  V x;
  double top=-1.e20;
  census.setup(min(stop,sec()+.20));
  for(int k=0;k<12&&sec()<stop;k++){
   Plan q;
   auto p=census.pack(k,q);
   if(p.empty())continue;
   double y=objective(p);
   if(y>top)x=p,h=q,top=y;
  }
  if(getenv("LOG"))fprintf(stderr,"seed %d %.6f\n",0,points(top));
  if(x.empty())x=fallback,h=planOf(x);
  offer(x);
  auto z=engine.search(x,h.next,min(stop,sec()+realvar("FIRST",.31)));
  initial=record;
  if(!winner.empty())z=winner;
  while(sec()+.06<stop){
   auto anchor=z;
   double t=sec();
   model.solve(h,&anchor,.15+.28*dice.u(),.85+.12*dice.u(),false);
   auto guide=planOf(anchor);
   for(int v=0;v<n;v++)h.rank[v]=(h.rank[v]+12*guide.rank[v])/13;
   solverTime+=sec()-t;
   double peak=-1.e20;
   V candidate;
   for(int j=0;j<4;j++){
    auto p=decode(h,.005+.042*j,.73+.18*dice.u(),.06,.23+.13*j,&anchor);
    if(p.empty())continue;
    double y=objective(p);
    if(y>peak)candidate=p,peak=y;
   }
   if(candidate.empty())candidate=anchor;
   auto nxt=engine.search(candidate,h.next,min(stop,sec()+realvar("REPAIR",.091)),.64);
   if(objective(nxt)>objective(z))z=nxt,accepted++;
   else if(dice(5)==0&&!winner.empty())z=winner;
   passes++;if(passes%6==0&&archive.count&&sec()+.04<stop){archive.apply(min(stop,sec()+.025));if(!winner.empty())z=winner;}
  }
 }
} destroyer;
