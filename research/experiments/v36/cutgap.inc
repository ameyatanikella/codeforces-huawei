 struct Half{
  Mask taken;
  double raw;
  ll volume;
  int tail;
  Back back;
 };
 Half dictionary[M][W],leaves[2][W];
 int coverage[M],batch=0,firstSweep=0;
 int gap=atoi(envs("BRIDGE","2")),period=atoi(envs("PERIOD","5")),keep=atoi(envs("KEEPMAX","36"));
 int limitD=atoi(envs("LAYER","0")),shrinkGap=atoi(envs("SHRINK","0"));
 int inspect=atoi(envs("INSPECT","0"));
 ll pairs=0,admit=0,complete=0,accepted=0;
 double baseD;
 struct Seal{
  double value;
  int n,p,b,g,id[6];
 };
 double arcD(int a,int b,bool rev)const{return rev?w(b,a):w(a,b);}
 void close(int layer,const Half&r,int p,const Half&left,int j,int missing,Mask holes,int at,int last,ll volume,double score,bool rev,int*items,Seal&win){
  if(!holes){
   ++complete;
   double value=(score+left.raw+arcD(last,left.tail,rev)-double(volume)*left.volume*INV_B-baseD)/unit;
   if(value>win.value){
    win={value,layer,p,j,missing,{}};
    copy_n(items,missing,win.id);
   }
   return;
  }
  Mask remain=holes;
  while(remain){
   int i=remain.pop();const Job&z=job[i];
   if(at<z.early||at>z.late||(z.pred&(holes|left.taken)))continue;
   Mask next=holes;next.del(i);
   items[missing-holes.count()]=i;
   double raw=score+arcD(last,z.from,rev)-double(volume)*z.p*INV_B;
   close(layer,r,p,left,j,missing,next,at+z.len,z.last,volume+z.o,raw,rev,items,win);
  }
 }
 void visit(Line*y,int n,int k,bool rev,Seal&win,double stop){
  const int m=units;
  int missing=gap;
  if(limitD==1)missing=1+(k/period)%gap;
  if(limitD==2)missing=(k/period)%(gap+1);
  const int other=m-2-k-missing;
  if(other<0||!coverage[other])return;
  int N1=n,N2=coverage[other];
  int chosen[W],against[W];
  auto bestfew=[&](int*t,Half*h,int sz){
   int cnt=min(sz,keep);
   if(!shrinkGap||cnt==sz){
    for(int i=0;i<cnt;i++)t[i]=i*sz/cnt;
   }else{
    for(int i=0;i<sz;i++)t[i]=i;
    nth_element(t,t+cnt,t+sz,[&](int u,int v){return h[u].raw>h[v].raw;});
   }
   return cnt;
  };
  N1=bestfew(chosen,leaves[(k+1)&1],N1);
  N2=bestfew(against,dictionary[other],N2);
  for(int a=0;a<N1;a++){
   if((a&15)==0&&elapsed()>stop)return;
   int p=chosen[a];Half&r=leaves[(k+1)&1][p];Mask rem=y[p].rem;
   for(int b=0;b<N2;b++){
    int j=against[b];const Half&left=dictionary[other][j];
    ++pairs;
    if((left.taken.a&~rem.a)||(left.taken.b&~rem.b))continue;
    ++admit;
    Mask holes={rem.a^left.taken.a,rem.b^left.taken.b};
    if(inspect&&holes.count()!=missing)abort();
    int chain[6];
    close(k,r,p,left,j,missing,holes,y[p].tm,r.tail,r.volume,r.raw,rev,chain,win);
   }
  }
 }
 void reconstructD(const Seal&win,int m,int*reorder){
  int j=win.p;
  for(int i=win.n;i>=0;--i){
   auto b=route[i][j];
   reorder[i]=b.job;j=b.father;
  }
  int n=win.n+1;
  for(int i=0;i<win.g;i++)reorder[n++]=win.id[i];
  j=win.b;
  for(int i=m-n-1;i>=0;--i){
   auto b=dictionary[i][j].back;
   reorder[n++]=m-1-b.job;j=b.father;
  }
  if(n!=m)abort();
 }
