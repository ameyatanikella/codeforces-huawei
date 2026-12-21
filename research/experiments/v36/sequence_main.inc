// Infer the joint set of breaks. The forward recursion filters the two
// states, the backward recursion gives both marginals and one joint draw.
struct PathBreaks{
 int uses=atoi(envs("USES","3")),form=atoi(envs("FORM","16"));
 double amount=atof(envs("AMOUNT","1")),delay=atof(envs("DELAY",".15"));
 double weight[2][16]={
  {UNARY121},
  {PAIRED121}
 };
 double p[505],filter[505],inter[505],mean=0;
 bool mark[505];
 RNG random{163621};
 long long calls=0,chosen=0,moves=0;
 void infer(const State&s,const WindowPenalty&w,double step){
  unsigned prev=0;
  double last=0.;auto c=weight[form==16];
  int start=recent.count==16?recent.slot:0;
  double total=0;
  for(int i=0;i<N-1;i++){
   int u=s.p[i],v=s.p[i+1];unsigned mem=0;
   for(int j=0;j<recent.count;j++)if(recent.next[u][(j+start)&15]==v)mem|=1u<<j;
   double x[16];Disappear::attributes(s,w,i,step,mem,prev,x);
   double z=0;for(int k=0;k<14;k++)z+=c[k]*x[k];
   double a=exp(z)*(1-last+last*(inter[i]=exp(c[14]+c[15]*x[15])));
   last=filter[i]=a/(a+1.);prev=mem;
  }
  double q=0.;bool after=false;
  for(int i=N-2;i>=0;i--){
   double h=filter[i],z=i==N-2?h:h*inter[i+1];
   double other=z/(1-h+z);
   p[i]=q=h+(other-h)*q;
   mark[i]=after=random.uni()<(after?other:h);
   total+=q;
  }
  mean=total/(N-1);
 }
 void update(const State&s,const WindowPenalty&w,double step){
  if(step<delay||!uses||!recent.count||N<50)return;
  ++calls;infer(s,w,step);
  if(uses&1){
   static pair<double,int>rank[505];
   for(int i=0;i<N-1;i++){
    int u=s.p[i],v=s.p[i+1];
    double ev=sv(u,v)*s.invQG-.002*rv(u,v);
    double loss=max(0.,BESTV[u]-ev)+gammaX*bid[v];
    rank[i]={(1-amount)*loss/(.001+38*s.invQG)+amount*p[i],u};
   }
   nth_element(rank,rank+BADN-1,rank+N-1,greater<pair<double,int>>());
   for(int i=0;i<BADN;i++)BADA[i]=rank[i].second;
  }
  if(uses&2){
   na=0;
   for(int i=0;i<N-1;i++)if(mark[i])active[na++]=s.p[i];
   chosen+=na;
  }
  if(uses&4){
   int a=0;
   for(int i=0;i<N;i++){
    if(i==N-1||mark[i]||i-a>=15||random.range(18)==0){
     for(int k=a;k<=i;k++)coalFwd[s.p[k]]=i-k+1,coalBwd[s.p[k]]=k-a+1;
     a=i+1;++moves;
    }
   }
  }
 }
} pattern;
