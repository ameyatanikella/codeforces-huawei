// Units are comparable to the median single-arc search charge. This
// experiment asks which neighbours could be part of a later good route.
static constexpr int NF=28;
struct Features{float f[NF];};
struct Ranker{
 Near alpha;
 int L[505],H[505],a[505],b[505];
 double delta[505][505],unit,scale;
 double cf[NF]={};
 void update(const State&s){
  alpha.build(s,10,.55,.17);
  unit=alpha.unit;scale=1./unit;
  for(int u=0;u<N;u++){
   L[u]=lo[u];H[u]=hi[u];
   for(int t:pred[u])L[u]=max(L[u],s.pos[t]+1);
   for(int t:succ[u])H[u]=min(H[u],s.pos[t]-1);
   int i=s.pos[u];a[u]=s.at(i-1);b[u]=s.at(i+1);
   for(int j=0;j<=N;j++){
    delta[u][j]=((s.PO[j]-s.PO[i])*PIN[u]-(s.PP[j]-s.PP[i])*O[u])*INV_B*scale;
   }
  }
 }
 double current(const State&s,int u,int v){
  if(u<0||v<0)return .2;
  return ((sv(u,v)*s.invQG-.002*rv(u,v))-res[u]-bid[v])*scale;
 }
 Features measure(const State&s,int u,int v){
  int i=s.pos[u]+1,j=s.pos[v];
  double g=sv(u,v)*s.invQG*scale,r=-.002*rv(u,v)*scale;
  double x=(bid[v]+res[u])*scale;
  double d1=clamp(delta[v][i],-1.,3.),d2=clamp(delta[u][j],-1.,3.);
  auto diff=[&](int v,int k){return min(1.,.10*max(0,max(L[v]-k,k-H[v])));};
  double walk1=diff(v,i-(i>j)),walk2=diff(u,j-(i<=j));
  double z=alpha.gap[u][v],t=alpha.price(u,v);
  double shift=abs(i-j),native=double(i>j);
  double c=current(s,a[v],v),d=current(s,u,b[u]);
  double pre=min(2.,max(.0,tax[u][v]*scale));
  double alt=0;
  if(a[v]>=0&&b[v]>=0)alt=max(alt,current(s,a[v],b[v])-current(s,v,b[v]));
  if(a[u]>=0&&b[u]>=0)alt=max(alt,current(s,a[u],b[u])-current(s,a[u],u));
  double nextw=max(current(s,v,b[v]),current(s,a[u],u));
  double dv=min(1.,.10*WindowPenaltyDistance(v,i-(i>j))),du=min(1.,.10*WindowPenaltyDistance(u,j-(i<=j)));
  double q[]={g,r,x,g+r-x,min(0.,g+r-x),min(.25,z),min(1.5,z),double(z<.0001),t,c,d,min(c,d),min(d1,d2),max(d1,d2),min(walk1,walk2),max(walk1,walk2),shift/N,min(shift,48.)/48,double(shift<=10),native,pre,alt,nextw,min(dv,du),max(dv,du),min(d1+walk1,d2+walk2),min(0.,min(d1,d2)),double(shift<3)};
  static_assert(sizeof(q)==sizeof(double)*NF);
  Features ret;for(int z=0;z<NF;z++)ret.f[z]=float(q[z]);return ret;
 }
 int WindowPenaltyDistance(int v,int k){return max(0,max(lo[v]-k,k-hi[v]));}
};
static int learnRank(){
 vector<int>target(N);for(int&i:target)i=readInt()-1;
 State t;t.init(target);
 if(!validOrder(target))abort();
 static Ranker r;
 RNG rng(298713+N);
 FILE*out=fopen(getenv("SAVE"),"wb");
 const char*params=getenv("COEF");
 bool train=!params[0];
 for(int i=0;!train&&i<NF;i++){char*end=nullptr;r.cf[i]=strtod(params,&end);if(params==end)abort();params=end;}
 toll=.15;slotPrices();
 for(int h=0;h<5;h++){
  vector<int>order(N);for(int&i:order)i=readInt()-1;
  if(!validOrder(order))abort();
  State s;s.init(order);fill_n(res,N,0.);fill_n(bid,N,0.);
  edgePrices(s.invQG);alternatives(s);r.update(s);
  int m=0,total=0;
  static constexpr int models=7;
  int chosen[models][4]={};
  for(int u=0;u<N;u++){
   int y=t.at(t.pos[u]+1),c=s.at(s.pos[u]+1);if(y<0||y==c)continue;
   int rank[models]={},z=0;
   Features x[505];double val[505][models],label[505],weights[505];
   for(int v=0;v<N;v++){
    if(v==c||!canBeAdj(u,v))continue;
    auto&w=x[z];w=r.measure(s,u,v);auto f=w.f;
    double*row=val[z];row[0]=f[0]+f[1];
    row[1]=(weight[u][v]-.72*bid[v])/r.unit;row[2]=-r.alpha.gap[u][v]-.17*r.alpha.price(u,v);
    row[3]=f[3]-.42*f[9]-.6*f[25]-.25*f[16];
    row[4]=-f[8];row[5]=0.;
    for(int k=0;k<NF;k++)row[5]+=f[k]*r.cf[k];
    row[6]=f[3]-.42*f[9]-.6*f[25]-.12*f[16]-.19*f[17]+.14*f[18]-.24*f[15];
    label[z]=v==y;if(v==y)m=z;
    ++z;
   }
   if(!z||!label[m])abort();
   for(int k=0;k<models;k++){
    int p=0;for(int i=0;i<z;i++)p+=val[i][k]>val[m][k];
    int id=0;for(int a:{1,5,12,24})chosen[k][id++]+=p<a;
   }
   ++total;
   if(!train)continue;
   // Always keep the best-looking proposals and sample the rest,
   // independent of the held-out final path. Give sampled rows a weight.
   float cut[505];for(int i=0;i<z;i++)cut[i]=float(val[i][3]);
   int keep=min(10,z);nth_element(cut,cut+keep-1,cut+z,greater<float>());
   int q=0;for(int i=0;i<z;i++){
    bool near=float(val[i][3])>=cut[keep-1],include=near||!rng.range(18);
    weights[i]=(include||i==m)?(near?1.:18.):0;
    if(i==m)weights[i]=1.;
    q+=weights[i]>0;
   }
   fwrite(&q,sizeof(int),1,out);
   auto emit=[&](int i){float d=weights[i];fwrite(&d,4,1,out);fwrite(&x[i],sizeof(Features),1,out);};
   emit(m);for(int i=0;i<z;i++)if(i!=m&&weights[i])emit(i);
  }
  printf("%d %d",h,total);for(auto&k:chosen)for(int p:k)printf(" %d",p);puts("");
 }
 fclose(out);return 0;
}
