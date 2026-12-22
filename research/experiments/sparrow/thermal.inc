// Observe an edge in the original orientation even when the walk
// is mirrored. Estimate how the neighborhoods of its endpoints evolve.
struct Thermal{
 CONF
 int last[506],prior[506],where[506],age[506];
 float changed[506],distance[506],bounce[506],heat[506];
 bool ready=false;
 DIAG
 void update(const State&s,double f){
  if(!mode||f<.025||f>=.977){ready=false;return;}
  float a[506];double mu=0,ss=0;
  for(int k=0;k<=N;k++){
   int u=k?s.p[k-1]:N,v=k<N?s.p[k]:N;
   int i=mirrored?v:u,j=mirrored?u:v;
   int slot=mirrored?N-k:k;
   bool diff=!ready||last[i]!=j;
   if(!ready){prior[i]=-1;where[i]=slot;}
   age[i]=diff?0:age[i]+1;
   double b=(mode&16)?.36:.09;
   changed[i]+=b*(diff-changed[i]);
   distance[i]+=b*(log1p(abs(slot-where[i]))-distance[i]);
   where[i]=slot;
   bounce[i]+=b*((diff&&prior[i]==j)-bounce[i]);
   if(diff){prior[i]=ready?last[i]:-1;last[i]=j;}
   double z=log1p(age[i]);
   if((mode&7)==2)z=-changed[i];
   if((mode&7)==3)z=bounce[i];
   if((mode&7)==4)z=-distance[i];
   if((mode&7)==5)z=changed[i]-2*bounce[i];
   if((mode&7)==6){
    double w=u<N&&v<N?(res[u]+bid[v]-sv(u,v)*s.invQG+.002*rv(u,v))/scal:0.;
    z=(.25+z)*max(0.,w);
   }
   a[i]=z;mu+=z;ss+=z*z;
  }
  mu/=N+1;
  double dev=max(.035,sqrt(max(0.,ss/(N+1)-mu*mu)));
  double amp=(mode&32)?.34:.14;
  amp*=clamp((f-.03)*10,0.,1.)*clamp((.97-f)*7.,0.,1.);
  if(mode&8)amp=-amp;
  for(int i=0;i<=N;i++)heat[i]=amp*clamp((a[i]-mu)/dev,-1.4,1.4);
  ready=true;
  VERIFY
 }
 double factor(const State&s,const Move&m){
  if(!ready||m.type)return 1.;
  auto value=[&](int k){
   int v=mirrored?s.at(k):s.at(k-1);
   return heat[v<0?N:v];
  };
  double a=value(m.a),b=value(m.b),c=value(m.c+1);
  double z=(mode&64)?max({a,b,c}):(a+b+c)*.46;
  double x=1.+z*(1.+.5*z);
  RECORD
  return x;
 }
} thermal;
