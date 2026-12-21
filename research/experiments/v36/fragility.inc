struct Fragility{
 static constexpr int F=26;
 struct Mask{uint64_t a,b;double total,scale;};
 short observed[128][505],inc[128][505],loc[128][505];
 double high0[505],low0[505],unit;
 Mask hold[505];
 int endpoint[505],begin[505];
 using X=array<float,F>;X arr[505];
 void prepare(const State&s){
  unit=.001+38*min(.01,s.invQG);
  fill_n(endpoint,N,-2);fill_n(begin,N,-2);
  fill_n(low0,N,-1.e9);fill_n(high0,N,-1.e9);
  for(int a=0;a<N;a++)for(int b=0;b<N;b++)if(weight[a][b]>-1.e6){
   double q=(sv(a,b)*s.invQG-.002*rv(a,b)-res[a]-bid[b]-.16*tax[a][b])/unit;
   low0[a]=max(low0[a],q);high0[b]=max(high0[b],q);
  }
  for(int step=0;step<128;step++){
   int row=min(net.n-1,int(net.n*(step+.5)/128));
   for(int i=0;i<N;i++){
    int v=net.p[row][i];loc[step][v]=i;
    observed[step][v]=i+1<N?net.p[row][i+1]:N;
    inc[step][v]=i?net.p[row][i-1]:N;
   }
  }
 }
 void build(const State&s,int k){
  int a=s.p[k-1],b=s.p[k];
  if(endpoint[k]==b&&begin[k]==a)return;
  begin[k]=a;endpoint[k]=b;
  Mask z{};double f[4]={},vis=0,hear=0,out0=0,in0=0,hits=0,stay=0,near=0,distance=0;
  int len=0,best=0;
  for(int t=0;t<128;t++){
   bool live=observed[t][a]==b;
   if(live){
    (t<64?z.a:z.b)|=1ull<<(t&63);hits++;
    f[t/32]++;vis+=!len;best=max(best,++len);
   }else len=0;
   if(t){out0+=observed[t][a]!=observed[t-1][a];in0+=inc[t][b]!=inc[t-1][b];}
   int i=loc[t][a],j=loc[t][b];
   stay+=i==k-1&&j==k;hear+=abs(i-k+1)<=2&&abs(j-k)<=2;
   near+=!live&&abs(i+1-j)<=4;
   distance+=min(100,abs(i+1-j));
  }
  double prob=hits/128;
  z.total=hits;z.scale=1./sqrt((hits+3)*(131-hits));hold[k]=z;
  double cash=(sv(a,b)*s.invQG-.002*rv(a,b))/unit;
  double edge=cash-(res[a]+bid[b])/unit;
  double margin=edge-.16*tax[a][b]/unit;
  double slack=min({hi[a]-k+1,hi[b]-k,k-1-lo[a],k-lo[b]});
  double x[]={
   prob,f[0]/32,f[3]/32,(f[2]+f[3])/64,log1p(hits),log(129-hits),
   log(65-f[2]-f[3]),log(33-f[3]),log1p(vis),best/128.,len/128.,
   stay/128.,hear/128.,near/128.,log1p(distance/128),
   log(1+out0),log(1+in0),cash,edge,max(0.,edge),min(tax[a][b]/unit,1.),
   min(1.,low0[a]-margin),min(1.,high0[b]-margin),log1p(max(0.,slack)),
   double(slack==0),memory0.strength(a,b)
  };
  static_assert(sizeof(x)==F*sizeof(double));copy_n(x,F,arr[k].begin());
 }
 double corr(int i,int j)const{
  auto x=hold[i],y=hold[j];int both=__builtin_popcountll(x.a&y.a)+__builtin_popcountll(x.b&y.b);
  return (128*both-x.total*y.total)*x.scale*y.scale;
 }
} fault;
