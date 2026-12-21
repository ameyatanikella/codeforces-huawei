// Persistent, directed path records for membership sets discovered during
// independent scans of a single incumbent. Extend through any earlier
// prefix of the same members, even one generated with different pieces.
struct Relay{
 static constexpr int A=65536,C=1750000,V=72;
 struct Prev{int node;uint16_t id,l,r;};
 struct Label{uint64_t set;double f;ll mass;int node,tail;};
 Label dict[2][A][2],line[2][W],full[2][505];Prev rec[C];
 int16_t orders[V][505];
 int ver=-1,used=0,height=0,lens[M];uint8_t length[M][W];
 int root[2]={};
 double hi=-1e30,inv,local=0;
 int size=atoi(envs("TABLE","16384")),modes=atoi(envs("MODE","3")),count=atoi(envs("ALT","1"));
 int levels=atoi(envs("LIFE","6")),prune=atoi(envs("FORGET","0"));
 double share=atof(envs("MONEY","1"));
 uint64_t keys[505];
 double sum[505];
 ll visits=0,hits=0,meets=0,seeds=0,aliases=0,rewards=0;
 double unitLink(int i,int j)const{
  unsigned u=junction[i][j];return (u&524287)*inv-2.e-6*(u>>19);
 }
 double join(bool rev,int a,int b)const{return rev?unitLink(b,a):unitLink(a,b);}
 int slot(uint64_t key){return ((key^(key>>32))*1540483477UL)&unsigned(size-1);}
 double proxy(const Label&q,int rev){
  return q.f+(q.tail==N?0.:share*(rev?bid[q.tail]:res[q.tail]));
 }
 void insert(Label q,int rev){
  auto d=dict[rev][slot(q.set)];
  for(int h=0;h<count;h++)if(d[h].node&&d[h].set==q.set&&d[h].tail==q.tail){
   if(d[h].f<q.f)d[h]=q;
   return;
  }
  if(d[0].node&&d[0].set!=q.set){d[1].node=0;d[0]=q;return;}
  if(count==1){
   if(!d[0].node||proxy(q,rev)>proxy(d[0],rev))d[0]=q;
   return;
  }
  if(!d[0].node)d[0]=q;
  else if(!d[1].node)d[1]=q;
  else{
   int k=proxy(d[0],rev)>proxy(d[1],rev);
   if(proxy(q,rev)>proxy(d[k],rev))d[k]=q;
  }
 }
 int store(int prev,int l,int r){
  if(used+1>=C)abort();
  rec[++used]={prev,(uint16_t)ver,(uint16_t)l,(uint16_t)r};return used;
 }
 void update(const State&s){
  ++ver;if(ver>=V)abort();
  copy_n(s.p.data(),N,orders[ver]);
  inv=s.invQG*.001;
  keys[0]=0;sum[0]=0;
  for(int i=0;i<N;i++){
   int v=s.p[i];
   keys[i+1]=keys[i]^net.key[v];
   sum[i+1]=sum[i]+(i?unitLink(s.p[i-1],v):0.)-s.PO[i]*PIN[v]*INV_B;
  }
  for(int i=0;i<=N;i++){
   int a=i?s.p[i-1]:N,b=i<N?s.p[i]:N;ll p=s.PP[N]-s.PP[i];
   double suffix=sum[N]-sum[i]-unitLink(a,b)+s.PO[i]*p*INV_B;
   full[0][i]={keys[i],sum[i],s.PO[i],store(0,0,i),a};
   full[1][i]={keys[i],suffix,p,store(0,i,N),b};
   insert(full[0][i],0);insert(full[1][i],1);
  }
  hi=sum[N]+2e-12;
 }
 void log(const State&s,int l,int r,int m,bool rev,int stop,Back (&route)[M][W],Job*jobs){
  if(!stop||!levels)return;
  bool different=ver>=0&&!equal(s.p.begin(),s.p.end(),orders[ver]);
  if(used+2*N+8+m*W>=C||ver+1==V||(prune&&different)){
   used=0;ver=-1;memset(dict,0,sizeof dict);
  }
  if(ver<0||different){
   // Freeze the tangent while dictionaries from earlier scans remain alive.
   double old=inv;
   update(s);
   if(ver&&abs(inv-old)>1.e-25)abort();
  }
  ++seeds;hi=sum[N]+2.e-12;root[0]=root[1]=0;
  Label*a=line[0],*b=line[1];a[0]=full[rev][rev?r:l];
  // Only keep the ancestry of labels with a continuation through a
  // tunable number of layers. Process these in topological order.
  for(int k=0;k<stop;k++)memset(length[k],1,lens[k]);
  for(int k=stop;k-->1;)for(int j=0;j<lens[k];j++){
   auto&p=length[k-1][route[k][j].father];p=max<int>(p,1+length[k][j]);
  }
  double in[M];uint64_t delta[M];
  for(int i=0;i<m;i++){
   Job&z=jobs[i];int u=z.at,v=z.to;
   delta[i]=keys[u]^keys[v];
   in[i]=sum[v]-sum[u]-(u?unitLink(s.p[u-1],s.p[u]):0.)
        +s.PO[u]*(s.PP[v]-s.PP[u])*INV_B;
  }
  for(int k=0;k<stop;k++){
   int depth=min(stop-k,levels);
   for(int j=0;j<lens[k];j++){
    if(length[k][j]<depth)continue;
    Back q=route[k][j];int i=q.job;
    const Job&z=jobs[i];const Label&from=a[q.father];
    int par=from.node;
    double best=from.f+join(rev,from.tail,z.from);
    if(modes&1){
     Label*other=dict[rev][slot(from.set)];
     for(int h=0;h<count;h++)if(other[h].node&&other[h].set==from.set&&other[h].node!=from.node){
      ++hits;
      double t=other[h].f+join(rev,other[h].tail,z.from);
      if(t>best+1.e-13)best=t,par=other[h].node;
     }
    }
    aliases+=par!=from.node;visits++;
    Label w={from.set^delta[i],best+in[i]-from.mass*z.p*INV_B,from.mass+z.o,store(par,z.at,z.to),z.last};
    b[j]=w;
    if(modes&2){
     Label*other=dict[!rev][slot(w.set)];
     for(int h=0;h<count;h++)if(other[h].node&&other[h].set==w.set){
      ++meets;
      double v=w.f+other[h].f+join(rev,w.tail,other[h].tail)-w.mass*other[h].mass*INV_B;
      if(v>hi){hi=v;root[rev]=w.node;root[!rev]=other[h].node;}
     }
    }
    insert(w,rev);
   }
   swap(a,b);
  }
 }
 void take(State&s){
  if(!root[0]||!levels)return;
  vector<int>ans(N);int e=0;
  int stack[505],n=0;for(int i=root[0];i;i=rec[i].node)stack[n++]=i;
  auto place=[&](int i){
   auto p=rec[i];
   if(e+p.r-p.l>N)abort();
   for(int j=p.l;j<p.r;j++)ans[e++]=orders[p.id][j];
  };
  while(n)place(stack[--n]);
  for(int i=root[1];i;i=rec[i].node)place(i);
  root[0]=root[1]=0;
  if(e!=N||!validOrder(ans))abort();
  State x;x.init(ans);
  double y=0.;
  for(int i=0;i<N;i++)y+=(i?unitLink(ans[i-1],ans[i]):0.)-x.PO[i]*PIN[ans[i]]*INV_B;
  if(abs(y-hi)>1e-8)abort();
  if(x.cost<=B&&x.F()>s.F()+1e-12)s=x,offerBest(s),rewards++;
 }
} relay;
