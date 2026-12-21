// Sample a route while distant changes are frequent, then allow the
// observed neighborhood to supplement the small static shortlists.
// The transpose lookup follows the mirrored objective. No score or
// ordering information is reused between problem instances.
struct Flint{
 int mode=0,samples=0,limit=512,observed=0;
 float heat[505][505],prior[505][505];
 int start[505],end[505];
 double unit=0,last=0;
 bool active=false,flip=false;
 ll added=0,recent=0,current=0,seen=0,backup=0,other=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  limit=mode&1?256:mode&2?2048:512;
 }
 void sample(const State&s,int it,double f){
  if((it&(limit-1))||f>(mode&4?.123:mode&8?.362:mode&16?.69:.207))return;
  ++samples;
  float w=mode&32?1.f:mode&64?float(.03+f*f*85):float(.2+7*f);
  last+=w;
  for(int k=1;k<N;k++){
   int u=s.p[k-1],v=s.p[k];if(mirrored)swap(u,v);
   heat[u][v]+=w;
  }
 }
 double at(int u,int v)const{return mirrored?heat[v][u]:heat[u][v];}
 bool refresh(const State&s,double f){
  if(f<(mode&128?.308:mode&256?.075:.161)||!samples)return false;
  if(active&&flip==mirrored&&observed==samples)return false;
  active=true;flip=mirrored;observed=samples;unit=.001+38*min(.01,s.invQG);
  if(mode&512)return true;
  for(int u=0;u<N;u++){
   int a=0;double peak=0;
   for(int v=0;v<N;v++){
    double n=at(u,v);
    if(n>peak)peak=n,a=v;
   }
   start[u]=a;
   for(int v=0;v<N;v++){
    double p=at(u,v)/last,z=0;
    if(mode&1024)z=min(1.,sqrt(p*5));
    else if(mode&2048)z=min(1.,p*6);
    else z=log(1.+400.*p)*.207;
    if(mode&4096)z+=.27*(v==a);
    if(mode&8192)z=clamp(z-.48*max(0.,(v==a?1.:0.)-2.*(1.-p)),0.,1.);
    if(mode&16384)z=min(.82,z);
    prior[u][v]=float(z);
   }
  }
  return true;
 }
 void expand(int u){
  auto &a=preferred[u];
  if(a.size()<24||!active)return;
  int keep=mode&32768?8:mode&65536?21:16;
  if(mode&131072)return;
  int hit[505]={};
  for(int i=0;i<keep;i++)hit[a[i]]=1;
  int n=0;double score[24];int to[24];
  for(int v=0;v<N;v++){
   if(hit[v]||weight[u][v]<-1e3)continue;
   double z=prior[u][v];int i=min(n,23-keep);
   if(n+keep>=24&&z<=score[i])continue;
   while(i&&z>score[i-1])score[i]=score[i-1],to[i]=to[i-1],--i;
   score[i]=z;to[i]=v;n=min(n+1,24-keep);
  }
  if(!n)return;
  int b=0;for(int i=0;i<n&&score[i]>0;i++){
   bool found=false;for(int j=keep;j<24;j++)found|=a[j]==to[i];
   if(!found)++added;
   hit[to[i]]=1;b++;
  }
  int x=keep;
  for(int i=keep;i<24&&x<24-b;i++)if(!hit[a[i]])a[x++]=a[i];
  for(int i=0;i<b;i++)a[x++]=to[i];
  if(x!=24)abort();
 }
 double out(int u,int v){
  return (mode&262144?0.:mode&524288?.5:mode&1048576?2.2:mode&2097152?-1.:1.1)*prior[u][v];
 }
 double incoming(int u,int v){
  return (mode&4194304?0.:mode&8388608?.11:mode&16777216?.51:.245)*unit*prior[u][v];
 }
 void show(long it,long acc){fprintf(stderr,"flint %ld %ld %d %lld\n",it,acc,samples,added);}
} flint;
