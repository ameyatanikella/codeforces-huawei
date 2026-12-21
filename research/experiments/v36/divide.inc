// Pick a required internal arc u -> v. Every other job in this interval
// is dealt onto one of two stable lists, the first ending at u and the
// second starting at v. Carry a range for the final list lengths.
struct Divide{
 static constexpr int M=64,W=24;
 using U=uint64_t;
 struct Node{
  U back;ll o,p;double f,rank;
  int i,j,L,H;
 };
 struct Row{
  Node cell[W];int n,last;
  void offer(Node x,int width){
   if(n==width&&cell[last].rank>=x.rank)return;
   int k;
   if(n<width)k=n++;
   else k=last;
   cell[k]=x;
   if(!k&&n==1)last=0;
   else if(last==k){
    for(int z=0;z<n;z++)if(cell[z].rank<cell[last].rank)last=z;
   }else if(cell[k].rank<cell[last].rank)last=k;
  }
 } buf[2][M+1];
 int width=atoi(envs("K","4")),maxSpan=atoi(envs("SPAN","48")),pad=atoi(envs("PAD","8")),trials=atoi(envs("ATTEMPTS","11")),method=atoi(envs("TYPE","0"));
 double guide=atof(envs("EDGE",".72")),forecast=atof(envs("LOOK",".4")),noise=atof(envs("SPREAD",".02"));
 ll calls=0,checks=0,visits=0,complete=0,won=0;
 double slope,eta;
 double arc(int u,int v){
  auto x=junction[u][v];return (x&524287)*slope-(x>>19)*.000002;
 }
 double ask(int x,int y,const State&s){
  double z=arc(x,y);
  double toll=tax[x][y];
  int a=s.pos[x],b=s.pos[y],u=s.at(a+1),v=s.at(b-1);
  double out=arc(x,u<0?N:u)-(u>=0?bid[u]:0.);
  double in=arc(v<0?N:v,y)-(v>=0?res[v]:0.);
  return z-.55*(bid[y]+res[x])-.45*(out+in)-.13*toll;
 }
 void test(State&s,RNG&rng,int l,int r,int u,int v){
  int m=r-l-2;
  int loK=max({0,lo[u]-l,lo[v]-l-1});
  int hiK=min({m,hi[u]-l,hi[v]-l-1});
  if(loK>hiK||isAnc(u,v))return;
  int before=l?s.p[l-1]:N,after=r<N?s.p[r]:N;
  calls++;
  int jobs[M],n=0;
  for(int i=l;i<r;i++)if(s.p[i]!=u&&s.p[i]!=v)jobs[n++]=s.p[i];
  U need[M]={},right=0,left=0;
  for(int t=0;t<m;t++){
   int x=jobs[t];
   if(isAnc(x,u)||isAnc(x,v))right|=1ull<<t;
   if(isAnc(u,x)||isAnc(v,x))left|=1ull<<t;
   for(int i=0;i<t;i++)if(isAnc(x,jobs[i]))need[t]|=1ull<<i;
  }
  if((right&left)||__builtin_popcountll(left)>hiK||m-__builtin_popcountll(right)<loK)return;
  double slope=s.invQG*.001;
  this->slope=slope;
  double unit=.001+38*min(.01,s.invQG);
  eta=unit*noise*rng.uni();
  ll o=O[u]+O[v],p=PIN[u]+PIN[v],leftO=s.PO[r]-s.PO[l]-o,leftP=s.PP[r]-s.PP[l]-p;
  // With each remaining job initially on the right, the reference
  // order is u, v and then the remaining jobs in their original order.
  double ref=0.;ll bill=0;
  for(int i=l;i<r;i++){
   int x=s.p[i];ref+=arc(i==l?before:s.p[i-1],x);
   bill+=(s.PO[i]-s.PO[l])*PIN[x];
  }
  ref+=arc(s.p[r-1],after);
  ll init=O[u]*PIN[v],total=o;
  for(int t=0;t<m;t++)init+=total*PIN[jobs[t]],total+=O[jobs[t]];
  Row*a=buf[0],*b=buf[1];
  a[0].cell[0]={0,o,p,arc(u,v)-ref-(init-bill)*INV_B,0,before,v,loK,hiK};
  a[0].n=1;
  double high=1e-11;U answer=0;
  int ca=0,cb=0;
  for(int t=0;t<m;t++){
   int x=jobs[t];U bit=1ull<<t;
   leftO-=O[x];leftP-=PIN[x];
   for(int k=ca;k<=cb+1;k++)b[k].n=0;
   int a0=cb+2,a1=-1;
   for(int k=ca;k<=cb;k++){
    int d=t-k,position=l+k,offset=l+d+2;
    bool can=!(right&bit)&&lo[x]<=position&&position<=hi[x],may=!(left&bit);
    for(int j=0;j<a[k].n;j++){
     auto&h=a[k].cell[j];visits++;
     auto add=[&](Node e,int k){
      int count=t+1-k;
      if(e.L>m-count||e.H<k||e.L>e.H)return;
      checks++;
      if(t+1==m){
       complete++;
       double z=e.f+arc(e.i,u)+arc(e.j,after);
       if(z>high)high=z,answer=e.back;
       return;
      }
      double p0=e.i==N?0.:res[e.i],p1=res[e.j];
      if(k==e.H)p0=arc(e.i,u)-(u==N?0.:bid[u]);
      if(m-count==e.L)p1=arc(e.j,after)-(after==N?0.:bid[after]);
      double f=e.f+guide*(p0+p1);
      if(forecast){
       double share=clamp((.5*(e.L+e.H)-k)/(m-t-1),0.,1.);
       f-=forecast*share*(e.p*leftO-e.o*leftP)*INV_B;
      }
      e.rank=f+eta*shock[rng.next()&65535];b[k].offer(e,width);
      a0=min(a0,k);a1=max(a1,k);
     };
     if(can&&k<h.H&&!(need[t]&h.back)){
      Node e=h;e.i=x;
      e.f+=arc(h.i,x)-(h.p*O[x]-h.o*PIN[x])*INV_B;
      add(e,k+1);
     }
     if(m-d>h.L&&may){
      Node e=h;e.j=x;e.back|=bit;e.o+=O[x];e.p+=PIN[x];
      e.f+=arc(h.j,x);
      e.L=max(e.L,lo[x]-offset);e.H=min(e.H,hi[x]-offset);
      add(e,k);
     }
    }
   }
   if(a1<0)break;
   swap(a,b);ca=a0;cb=a1;
  }
  if(high<=1.e-11)return;
  auto cand=s.p;int j=l;
  for(int i=0;i<m;i++)if(!(answer>>i&1))cand[j++]=jobs[i];
  cand[j++]=u;cand[j++]=v;
  for(int i=0;i<m;i++)if(answer>>i&1)cand[j++]=jobs[i];
  if(!validOrder(cand))abort();
  if(fullCost(cand)<=B&&scoreF(cand)>s.F()+1e-12)s.init(cand),offerBest(s),won++;
 }
 void attempt(State&s,RNG&rng){
  slope=s.invQG*.001;
  int u=-1,v=-1;
  double best=-1e30,unit=.001+38*min(.01,s.invQG);
  for(int t=0;t<trials;t++){
   int i=rng.range(N),x=s.p[i];int n=PREFN[x];if(!n)continue;
   int y=preferred[x][rng.range(1+rng.range(n))],j=s.pos[y];
   if(method==1||(!method&&rng.range(5)==0)){
    int h=min(N,maxSpan);j=(i+rng.range(2*h)-h+N)%N;
    if(i==j)continue;
    y=s.p[j];if(!canBeAdj(x,y))continue;
   }
   if(j==i+1||abs(i-j)>=maxSpan||abs(i-j)>M)continue;
   double score=ask(x,y,s)+unit*.35*shock[rng.next()&65535];
   if(score>best)best=score,u=x,v=y;
  }
  if(u<0)return;
  int i=s.pos[u],j=s.pos[v],l=min(i,j),r=max(i,j)+1;
  int spare=M+2-(r-l);
  int add=min({l,spare,rng.range(pad+1)});
  l-=add;r+=min({N-r,spare-add,rng.range(pad+1)});
  if(r-l<3)return;
  test(s,rng,l,r,u,v);
 }
 void apply(State&s,RNG&rng,double stop){
  if(N<5)return;
  while(elapsed()<stop)attempt(s,rng);
 }
};
