// Project a small independent set of vertices out of a route. Two
// placements per vertex, earliest and latest in the DAG, expose every
// prefix before and after that vertex. Intermediate positions can then
// be chosen jointly with the other routes by the prefix-set DP.
struct Island{
 int mode=0,limit=0,count=0,cycles=0,records=0,induced=0,check=0;
 int16_t buffer[Trellis::M][505];
 double spent=0,gain=0,next=0,step=0;
 int mover[4];
 void init(){
  mode=atoi(envs("MODE","0"));next=mode&1?.38:mode&2?.72:.565;
  step=mode&4?.032:mode&8?.159:.077;
  limit=mode&16?250:mode&32?1650:765;
  count=mode&64?2:mode&128?3:1;
 }
 void pick(const State&s,RNG&r,int first){
  double key[505]={};
  for(int t=0;t<12;t++){
   auto p=net.p[first+r.range(net.n-first)];
   for(int i=0;i<N;i++){
    int u=p[i];key[u]+=abs(s.pos[u]-i);
   }
  }
  auto lost=[&](int a,int b){
   if(a<0||b<0)return 0.;
   unsigned q=junction[a][b];
   return (res[a]+bid[b]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;
  };
  int idx[505];
  for(int j=0;j<N;j++){
   int i=s.p[j],u=s.at(j-1),v=s.at(j+1);
   double free=lost(u,i)+lost(i,v)-.7*lost(u,v);
   double w=log(1.+key[i]/72.);
   if(mode&256)w=0.;
   if(mode&512)w+=2.5*free;
   if(mode&1024)w+=1.3*(lost(u,i)+lost(i,v));
   if(mode&2048)w=.17*w+3.8*free;
   key[i]=w+shock[r.next()&65535]*(mode&4096?.17:.645);
   idx[j]=i;
  }
  for(int i=0;i<count;i++){
   int chosen=-1;
   for(int j=0;j<N;j++){
    int u=idx[j];if(chosen>=0&&key[chosen]>key[u])continue;
    bool ok=hi[u]>lo[u];
    for(int z=0;z<i;z++)if(mover[z]>=0)ok&=mover[z]!=u&&!isAnc(u,mover[z])&&!isAnc(mover[z],u);
    if(ok)chosen=u;
   }
   mover[i]=chosen;
  }
 }
 void place(int16_t*o,int v,bool right){
  if(v<0)return;
  int j=0;
  while(o[j]!=v)++j;
  int i=j;
  if(right){
   while(i+1<N&&!isAnc(o[i+1],v))o[i]=o[i+1],++i;
  }else{
   while(i>0&&!isAnc(v,o[i-1]))o[i]=o[i-1],--i;
  }
  o[i]=v;
 }
 void blend(int16_t*o,const int16_t*a,const int16_t*b,int pick){
  // The union and intersection of two order ideals are order ideals.
  int n=0;unsigned char seen[505]={};
  for(int j=0;j<N;j++){
   if(++seen[a[j]]==pick)o[n++]=a[j];
   if(++seen[b[j]]==pick)o[n++]=b[j];
  }
 }
 void cross(int16_t*o,int parity,int stride,RNG&r){
  for(int l=parity;l+stride<N;l+=stride+1){
   int i=l+(stride>1?r.range(stride+1):0);
   int j=i==l?l+stride:l;
   int h=i;
   if(i<j)while(h<j&&!isAnc(o[h+1],o[i]))h++;
   if(i>j)while(h>j&&!isAnc(o[i],o[h-1]))h--;
   if(i<h)rotate(o+i,o+i+1,o+h+1);
   if(i>h)rotate(o+h,o+i,o+i+1);
  }
 }
 void run(const State&s,RNG&r,double frac,double stop){
  next=frac+step;if(net.n<8)return;
  double before=elapsed();++cycles;
  int first=max(0,net.n-((mode&8192)?net.n:(mode&16384)?240:940));
  pick(s,r,first);int pool=0;
  auto add=[&](){
   if(mode&262144){
    if(!validOrder(vector<int>(buffer[pool],buffer[pool]+N),N))abort();
    ++check;
   }
   ++pool;
  };
  int k=0;int16_t old[505];copy_n(BEST.p.data(),N,old);
  int copies=(mode&98304)?2:(1<<count);
  int trials=max(1,limit/(copies+int(bool(mode&524288))));
  for(int z=0;z<trials;z++){
   if((z&63)==0&&elapsed()>=stop)break;
   int a=first+(net.n-first)*z/trials;
   auto src=net.p[a];
   if(!z)src=old;
   if(mode&1048576&&!(z&7))pick(s,r,first);
   auto other=(mode&131072)&&r.range(2)?old:net.p[clamp(a+r.range(39)-19,first,net.n-1)];
   if(mode&524288){copy_n(src,N,buffer[pool]);add();}
   for(int mask=0;mask<copies;mask++){
    auto p=buffer[pool];
    if(mode&32768)blend(p,src,other,mask+1);
    else{
     copy_n(src,N,p);
     if(mode&65536)cross(p,mask,mode&2097152?3:1,r);
     else for(int j=0;j<count;j++)place(p,mover[j],(mask>>j)&1);
    }
    add();
   }
   ++k;
  }
  if(!pool)return;
  induced+=pool;
  State y=BEST;
  double a=BEST_F;
  net.solve(y,stop,0,1.,buffer,pool);
  if(BEST_F>a+1.e-12)++records,gain+=100*(exp(BEST_F)-exp(a))/U;
  spent+=elapsed()-before;
 }
 void show(){
  fprintf(stderr,"island %d %d %d %d %.5f %.7f\n",cycles,induced,records,check,spent,gain);
 }
} island;
