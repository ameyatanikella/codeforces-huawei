struct GroupSearch{
 static constexpr int K=64,W=512,H=65536;
 struct Group{
  int l,r,head,tail,lo,hi,len;
  I p,o;U blockers,candidates;
 };
 struct Node{
  U pending;int tail,slot;double score;
 };
 struct Candidate{double score;int source,block,bin;U mask;};
 struct Parent{short source,block;};
 Group g[K];Node left[W],right[W];Candidate queue[W*K];
 Parent chain[K][W];
 int id[M],owner[M],prefix[K],cut[K+2],m;
 I sumO[K],sumP[K];
 double w[K][K],pot[K],slack[K],gain[K][K],noise[4096];
 int best[H],epoch[H]={},generation=0;
 int degree=knob("DEG",12),width=clamp(int(knob("WIDTH",180)),8,W);
 double balance=knob("BAL",.35),regret=knob("REGRET",.13),noiseRate=knob("SCATTER",.068);
 int calls=0,wins=0;
 static int first(U s){return __builtin_ctzll(s);}
 static U bit(int i){return 1ULL<<i;}
 static U below(int i){return bit(i)-1;}
 // A reversed interval exchanges the roles of prices and token counts.
 void prepare(bool rev){
  int low=cut[0],high=cut[m];
  fill_n(owner,n+1,-1);
  for(int i=0;i<m;i++){
   auto&a=g[i];int j=rev?m-1-i:i;
   a.l=cut[j];a.r=cut[j+1];a.len=a.r-a.l;
   a.lo=0;a.hi=high-low-a.len;a.o=a.p=0;
   a.head=answer.p[rev?a.r-1:a.l];a.tail=answer.p[rev?a.l:a.r-1];
   for(int k=a.l;k<a.r;k++){
    int v=answer.p[k];auto &x=job[v];owner[v]=i;
    int off=rev?a.r-1-k:k-a.l;
    a.lo=max(a.lo,(rev?high-1-x.hi:x.lo-low)-off);
    a.hi=min(a.hi,(rev?high-1-x.lo:x.hi-low)-off);
    a.o+=x.len;a.p+=x.rate;
   }
   if(rev)swap(a.o,a.p);
   sumO[i+1]=sumO[i]+a.o;sumP[i+1]=sumP[i]+a.p;prefix[i+1]=prefix[i]+a.len;
  }
  int l=low?answer.p[low-1]:0,r=high<n?answer.p[high]:0;
  g[m].tail=rev?r:l;g[m].head=rev?l:r;
  double slope=1e6/max(1.,fixedQ+answer.g);
  for(int i=0;i<=m;i++){
   Group&t=g[i];t.blockers=0;
   if(i<m)for(int j=t.l;j<t.r;j++){
    auto&x=job[answer.p[j]];
    for(int u:(rev?x.after:x.before))if(owner[u]>=0&&owner[u]!=i)t.blockers|=bit(owner[u]);
   }
   for(int j=0;j<=m;j++){
    int a=t.tail,b=g[j].head;
    w[i][j]=cash(rev?edge[b][a]:edge[a][b],slope)/unit;
   }
   int v=t.tail,u=g[i==m?0:i+1].head;
   pot[i]=.5*(w[i][i==m?0:i+1]+((rev?menu.pay[v]:menu.ask[v])-(rev?menu.ask[u]:menu.pay[u]))/unit);
  }
  // Compare the best alternative sale with the best alternative purchase.
  for(int pass=0;pass<2;pass++)for(int i=0;i<=m;i++){
   int j=i==m?0:i+1;
   double hi=-3,lo=-3;
   for(int k=0;k<=m;k++){
    int t=k==m?0:k+1;
    if(k==i)continue;
    if(i!=t)hi=max(hi,w[i][t]-w[k][t]+pot[k]-pot[i]);
    if(k!=j)lo=max(lo,w[k][j]-w[i][j]+pot[i]-pot[k]);
   }
   pot[i]+=balance*.35*(hi-lo);slack[i]=max(0.,-.5*(hi+lo));
  }
  for(int v=0;v<=m;v++){
   auto&t=g[v];t.candidates=0;
   List ranking;
   for(int j=0;j<=m;j++){
    int k=j?j-1:m;
    gain[v][j]=w[v][j]-w[k][j]+pot[k]-pot[v];
    if(j<m&&v!=j){
     int ref=prefix[v==m?0:v+1];
     double d=.003*abs(prefix[j]-ref)+.04*max({g[j].lo-ref,ref-g[j].hi,0});
     ranking.add(j,gain[v][j]-min(.7,d),min(degree,L));
    }
   }
   for(int i=0;i<ranking.cnt;i++)t.candidates|=bit(ranking.v[i]);
  }
 }
 void select(){
  double rank[M],slope=1.e6/max(1.,fixedQ+answer.g);
  int a=dice.pick(n),b=a;
  if(dice.pick(4)!=0){
   double cost=1.e9;
   for(int i=0;i<14;i++){
    int j=dice.pick(n-1)+1,u=answer.p[j-1];auto&q=menu.out[u];if(!q.cnt)continue;
    int k=owner[q.v[dice.pick(min(10,q.cnt))]];
    if(!k||abs(k-j)>n*.54)continue;
    int v=answer.p[k-1],x=answer.p[j],y=answer.p[k];
    double value=cash(edge[u][x],slope)+cash(edge[v][y],slope)-cash(edge[u][y],slope)-menu.ask[v]-menu.pay[x];
    if(value<cost){a=j;b=k;cost=value;}
   }
  }
  m=min(n,42+dice.pick(22));
  double lane=(1.+dice.uniform()*3.)*m,mix=dice.uniform()*.7;
  for(int k=1;k<n;k++){
   int u=answer.p[k-1],v=answer.p[k];int dist=min(abs(k-a),abs(k-b));
   double h=(cash(edge[u][v],slope)-menu.ask[u]-menu.pay[v])/unit;
   rank[k]=dist/lane+mix*h+.08*min(1.,menu.strong[u]/12.)+dice.uniform()*.22;
   id[k-1]=k;
  }
  nth_element(id,id+m-1,id+n-1,[&](int a,int b){return rank[a]<rank[b];});
  sort(id,id+m-1);
  copy_n(id,m-1,cut+1);cut[0]=max(0,cut[1]-1-dice.pick(5));cut[m]=min(n,cut[m-1]+1+dice.pick(5));
  if(cut[0]<7)cut[0]=0;if(n-cut[m]<7)cut[m]=n;
 }
 bool attempt(double stop){
  for(int i=0;i<n;i++)owner[answer.p[i]]=i;
  select();bool rev=dice.bits()&1;prepare(rev);
  U all=below(m);auto curr=left,next=right;int count=1;
  curr[0]={all,m,0,0};
  double tax=regret*(.2+1.6*dice.uniform()),amp=noiseRate*dice.uniform(),costScale=mu/unit,low=-1;
  int top=-1,end=0,last=0;double high=1e-8;
  for(int k=0;k<m&&count;k++){
   if(!(k%4)&&elapsed()>=stop)break;
   ++generation;int buckets[384]={},size=0;U tail=all&~below(k+1);
   for(int s=0;s<count;s++){
    const auto&t=curr[s];auto r=t.pending;
    int lead=first(r),deadline=100000,forced=-1;
    U test=r;
    while(test){int i=first(test);test&=test-1;if(g[i].hi<deadline)deadline=g[i].hi,forced=i;}
    if(t.slot>deadline)continue;
    U roots=r&~(r<<1);
    U adj=(g[t.tail].candidates|roots|bit(lead+1))&r;
    if(deadline==t.slot)adj=bit(forced);
    while(adj){
     int i=first(adj);adj&=adj-1;auto&x=g[i];
     if(x.lo>t.slot||x.hi<t.slot||(i!=forced&&t.slot+x.len>deadline)||(x.blockers&r))continue;
     I oc=0,pc=0;U pre=below(i)&r;
     while(pre){
      int l=first(pre),h=l+first(~(pre>>l));
      oc+=sumO[h]-sumO[l];pc+=sumP[h]-sumP[l];pre&=~below(h);
     }
     double score=t.score+gain[t.tail][i]-(x.o*pc-x.p*oc)*costScale;
     U mask=r^bit(i);
     if(mask==tail&&score+gain[i][k+1]>high){high=score+gain[i][k+1];top=s;end=k;last=i;}
     int gaps=__builtin_popcountll(mask&~(mask<<1));
     double fit=score-gaps*tax+noise[dice.bits()&4095]*amp;
     if(fit<low-.18&&count>width/2&&mask!=tail)continue;
     unsigned j=(mask*0x9e3779b97f4a7c15ull+U(i)*0xbf58476d1ce4e5b9ull)>>48;
     int z=best[j];
     if(epoch[j]==generation&&queue[z].mask==mask&&queue[z].block==i){
      if(score<=queue[z].score)continue;--buckets[queue[z].bin];
     }else{epoch[j]=generation;best[j]=z=size++;}
     int bin=116+int(clamp((fit-low)*130.,-116.,267.));buckets[bin]++;
     queue[z]={score,s,i,bin,mask};
    }
   }
   int take=width,b=383;
   while(b>0&&take>buckets[b])take-=buckets[b--];
   low=size>=width?low+(b-116)/130.:max(low-.15,-2.);
   count=0;
   for(int z=0;z<size&&count<width;z++){
    auto&x=queue[z];if(x.bin<b||(x.bin==b&&take--<=0))continue;
    chain[k][count]={(short)x.source,(short)x.block};
    next[count++]={x.mask,x.block,curr[x.source].slot+g[x.block].len,x.score};
   }
   swap(curr,next);
  }
  if(top<0)return false;
  int order[K];order[end]=last;
  for(int i=end;i-->0;){auto &item=chain[i][top];order[i]=item.block;top=item.source;}
  int output[M];copy_n(answer.p,n,output);
  int at=rev?cut[m]-prefix[end+1]:cut[0];
  for(int i=0;i<=end;i++){
   auto &x=g[order[rev?end-i:i]];
   for(int j=x.l;j<x.r;j++)output[at++]=answer.p[j];
  }
  return answer.evaluate(output);
 }
 void run(double stop){
  if(n<16)return;
  double f=answer.score;
  for(int i=0;i<4096;i++)noise[i]=-log(-log((i+.5)/4096.));
  while(elapsed()<stop){wins+=attempt(stop);++calls;}
  if(trace)fprintf(stderr,"groupCalls %d wins %d groupGain %.8f\n",calls,wins,points(answer.score)-points(f));
 }
} groups;
