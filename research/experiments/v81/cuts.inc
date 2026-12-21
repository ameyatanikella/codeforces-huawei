struct Cuts{
 static constexpr int D=16;
 struct R{int i;double a;};
 R list[505][32];
 int count[505],tail[505],start[505];
 double gain[505][505],price[505],unit;
 int low[505][505],high[505][505];
 int nx[505],chosen[D],at[D],len;
 bool seen[505]={};
 int depth=9,width=14;
 long trials=0,legal=0,live=0,checks=0;
 double slack=.23,limit=.15,fee=.20;
 void prepare(State&s,RNG&r){
  unit=.001+38*s.invQG;
  for(int i=0;i<=N;i++){
   tail[i]=i?s.p[i-1]:N;start[i]=i<N?s.p[i]:N;
   int a=tail[i],b=start[i];
   double ro=a<N?res[a]:0,co=b<N?bid[b]:0;
   double w=i&&i<N?sv(a,b)*s.invQG-.002*rv(a,b):0;
   price[i]=.5*(w-ro+co);
   if(!i||i==N)price[i]=i?-unit*.35:unit*.35;
   int l=-N,h=N;
   for(int j=i;j<N;j++){
    int v=s.p[j];l=max(l,lo[v]-j);h=min(h,hi[v]-j);
    low[i][j+1]=l;high[i][j+1]=h;
   }
  }
  for(int i=0;i<=N;i++){
   int a=tail[i];int n=0;
   auto link=[&](int j){int b=start[j];return a==N||b==N?0.:sv(a,b)*s.invQG-.002*rv(a,b);};
   double base=link(i)-price[i];
   for(int j=0;j<=N;j++){
    int b=start[j];double d=(link(j)-price[j]-base)/unit;
    gain[i][j]=d;
    if(abs(i-j)>90||i==j||a==b||(a!=N&&b!=N&&weight[a][b]<-1e5))continue;
    if((i==0&&b<N&&lo[b])||(j==N&&a<N&&hi[a]<N-1))continue;
    double z=d-fee*abs(i-j)*12/N;
    if(a<N&&b<N)z-=.13*min(3,min(WindowPenalty::distance(b,i),WindowPenalty::distance(a,j-1)));
    auto t=list[i];int k=min(n,width-1);
    if(n==width&&z<=t[k].a)continue;
    while(k&&z>t[k-1].a)t[k]=t[k-1],--k;
    t[k]={j,z};n=min(width,n+1);
   }
   count[i]=n;
  }
 }
 double best;vector<int>path;
 void test(State&s,int k,double benefit){
  ++checks;
  int first=chosen[0];
  int i=first,slot=first;
  ll bill=0,tokens=s.PO[first];
  int order[D],end[D];nx[chosen[k-1]]=first;
  for(int b=0;b<k-1;b++){
   i=nx[i];
   int j=N+1;
   for(int t=1;t<k;t++)if(chosen[t]>i)j=min(j,chosen[t]);
   if(j>N||slot-i<low[i][j]||slot-i>high[i][j])return;
   bill+=(tokens-s.PO[i])*(s.PP[j]-s.PP[i]);
   tokens+=s.PO[j]-s.PO[i];slot+=j-i;
   order[b]=i;end[b]=j;i=j;
  }
  if(nx[i]!=slot||s.cost+bill>B||benefit*unit<=bill*INV_B+best)return;
  ++live;
  auto p=s.p;int out=first;
  for(int b=0;b<k-1;b++){
   copy(s.p.begin()+order[b],s.p.begin()+end[b],p.begin()+out);out+=end[b]-order[b];
  }
  if(!validOrder(p)||fullCost(p)>B)return;
  ++legal;
  double v=scoreF(p)-s.F();
  if(v>best)best=v,path=std::move(p);
 }
 double stop;
 void step(State&s,int k,int a,double score){
  int first=chosen[0];
  if((++trials&4095)==0&&elapsed()>stop){stop=-1;return;}
  for(int b=0;b<count[a];b++){
   int i=list[a][b].i;
   if(i<=first||seen[i])continue;
   double z=score+gain[a][i];
   if(z< -slack)continue;
   nx[a]=i;chosen[k]=i;
   if(!(k&1)&&z+gain[i][first]>-limit)test(s,k+1,z+gain[i][first]);
   if(k+1<depth&&b<max(2,width-2*k)){
    seen[i]=true;step(s,k+1,i,z);seen[i]=false;
    if(stop<0)return;
   }
  }
 }
 bool run(State&s,RNG&r,int mode){
  stop=atof(envs("END","10"));
  width=atoi(envs("W","14"));depth=atoi(envs("DEPTH","7"));slack=atof(envs("SLACK",".24"));limit=atof(envs("LIMIT",".15"));fee=atof(envs("FEE",".2"));
  prepare(s,r);best=1.e-12;
  int start=r.range(N);
  for(int i=0;i<N&&stop>0;i++){
   chosen[0]=(start+i)%N;
   step(s,1,chosen[0],0);
  }
  if(best>1.e-12){s.init(path);offerBest(s);return true;}
  return false;
 }
};
