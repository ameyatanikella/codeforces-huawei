// Structural screen on a single trajectory. Track dispersed motion
// separately from short reversals at two observation scales.
struct Evolution{
 double p[32]={};
 int16_t arc8[505][8],prior[505];
 int seen=0;double corr=1.;
 Evolution(){
  auto q=getenv("VECTOR");
  if(q){
   if(strlen(q)!=32)abort();
   for(int i=0;i<32;i++)p[i]=q[i]-'1';
  }
  auto f=getenv("PLAN");
  if(f){
   for(double&x:p){
    char*end;x=strtod(f,&end);
    if(end==f||!isfinite(x)||abs(x)>1.01)abort();
    f=*end?end+1:end;
   }
  }
 }
 double schedule(double t)const{
  double a=2*t-1;
  return exp(.28*p[14]+.33*a*p[15]+.28*(1.-2.*a*a)*p[16]);
 }
 double update(const State&s,double t){
  int now=seen&7,last=(seen+7)&7;int dif=0,lag=0,nov=0;double dist=0;
  for(int k=0;k<N;k++){
   int u=s.p[k],v=s.at(k+1);auto &a=arc8[u];
   dif+=a[last]!=v;lag+=a[now]!=v;
   bool fresh=true;for(short q:a)fresh&=q!=v;
   nov+=fresh;dist+=min(12,abs(prior[u]-k));
   a[now]=v;prior[u]=k;
  }
  if(++seen<10)return 1.;
  double x=(dif+.03*N),d=dif/double(N);
  double saturation=lag/(N*(1.-pow(1.-d,8))+.02*N);
  double cold=clamp(saturation-(.64-.43*t),-.55,.55);
  double fresh=clamp(nov/x-(.57-.38*t),-.55,.55);
  double shift=clamp(dist/(9.*x)-(1.23-.46*t),-.55,.55);
  corr=exp(clamp(.94*p[11]*cold+.82*p[12]*fresh+.75*p[13]*shift,-.48,.48));
  return corr;
 }
} evo;
