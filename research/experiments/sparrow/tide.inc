// Detect short return cycles by endpoint totals. The record changes acceptance
// only. A collision can never make an illegal move valid.
struct Tide {
 int mode=0,at=0,full[32768],dropped[505][505],removed[505],old[505],touched[505],n;
 double rate0=0,rate1=0;
 int span0=32,span1=30;
 int index(ll c,ll g,ll e)const{
  uint64_t t=c*0x9e3779b97f4a7c15ULL+g*0x8790f6a1bc12b059ULL+e*0xd6e8feb86659fd93ULL;
  return t>>49;
 }
 void start(int m){
  mode=m;
  span0=mode&4?192:mode&8?4:32;
  span1=mode&16?N*2:mode&32?8:24+N/7;
  at=2048;
 }
 void prepare(double temp,double f){
  double beta=mode&64?.43:mode&128?3.5:1.28;
  if(mode&1024)beta*=max(0.,min(1.,(.98-f)*4));
  rate0=mode&1?((mode&512)?1.:temp*beta):0;
  rate1=mode&2?temp*beta*.65:0;
 }
 int next(const State&s,int u)const{
  int j=s.pos[u]+1;
  return j<N?s.p[j]:N;
 }
 bool avoid(const State&s,const Move&m,double gain)const{
  if(rate0&&gain<rate0&&at-full[index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi)]<=span0)return true;
  if(!rate1||m.type)return false;
  auto loss=[&](int i,int j){
   if(!i)return 0.;
   int u=s.p[i-1],v=j==N?N:s.p[j];
   int dt=at-((mode&256)?(old[u]==v?removed[u]:0):dropped[u][v]);
   return max(0.,1.-double(dt)/span1);
  };
  return gain<rate1*(loss(m.a,m.b)+loss(m.b,m.c+1)+loss(m.c+1,m.a));
 }
 struct Cut{
  int a[3],v[3];
  Cut(const State&s,const Move&m){
   if(!(tideMode()&2))return;
   a[0]=m.a?s.p[m.a-1]:N;a[1]=s.p[m.b-1];a[2]=s.p[m.c];
   v[0]=s.p[m.a];v[1]=s.p[m.b];v[2]=m.c+1<N?s.p[m.c+1]:N;
  }
  static int tideMode();
 };
 void commit(const State&s,const Cut&c){
  if(!rate1)return;
  for(int i=0;i<3;i++)if(c.a[i]!=N&&next(s,c.a[i])!=c.v[i]){
   int u=c.a[i],v=c.v[i];dropped[u][v]=at;old[u]=v;removed[u]=at;
  }
 }
 void record(const State&s){
  full[index(s.cost,s.Gi,s.Ei)]=++at;
 }
} tide;
int Tide::Cut::tideMode(){return tide.mode;}
