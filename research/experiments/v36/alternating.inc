 // Alternating variable blocks and separators. The separator in layer
 // t is fixed, so no label for the previous block is needed.
 static constexpr int K0=18,H0=1<<K0;
 struct Val{double score,key;long long o;int when,used,which,tag;};
 Val bag[H0];int queue[H0];
 double bath=atof(envs("BATH","0"));
 int hop=atoi(envs("HOPS","7")),number=atoi(envs("PARTS","12"));
 void solve(State&s,RNG&rng,int l,int r,bool rev,double stop,double temp){
  prepare(s,rng,l,r,rev);int m=units,n=m/2;
  if(m!=2*n+1||!n||n>K0)return;
  calls++;
  double inv=INV_B/unit;
  int head=0,end=1;
  queue[0]=0;bag[0]={0,0,job[0].o,job[0].len,1,0,int(calls)};
  double reward[K0][K0],origin=0;
  for(int t=0;t<n;t++){
   auto&z=job[2*t+2];
   for(int i=0;i<n;i++){
    int g=2*i+1;
    reward[t][i]=value[2*t][g]+value[g][2*t+2]-job[g].o*z.p*inv;
   }
   origin+=reward[t][t]-po[2*t+1]*(job[2*t+1].p+z.p)*inv;
  }
  while(head<end){
   if(!(head&127)&&elapsed()>=stop)return;
   int old=queue[head++],t=__builtin_popcount(old);if(t==n)break;
   auto&q=bag[old];visits++;
   int w=2*t+2;
   auto&z=job[w];
   double unit=q.o*inv;
   for(unsigned left=((1U<<n)-1)^old;left;left&=left-1){
    int i=__builtin_ctz(left),j=i+i+1;auto&x=job[j];int at=q.when+x.len;
    if(q.when<x.early||q.when>x.late||at<z.early||at>z.late)continue;
    U64 mem=usedJobs[old];
    if((x.pred.a&~mem)||(z.pred.a&~(mem|(1ULL<<j))))continue;
    int to=old|(1<<i);double f=q.score+reward[t][i]-(x.p+z.p)*unit;
    ++checked;
    auto&v=bag[to];double key=f;
    if(temp)key+=temp*shock[rng.next()&65535];
    if(v.tag!=calls){
     usedJobs[to]=mem|(1ULL<<j)|(1ULL<<w);
     queue[end++]=to;v={f,key,q.o+x.o+z.o,at+z.len,0,i,int(calls)};
    }else if(!temp){
     if(f>v.score)v.score=f,v.which=i;
    }else{
     if(key>v.key)v.key=key,v.which=i;
     double d=abs(f-v.score)/temp;v.score=max(f,v.score);
     if(d<18.)v.score+=temp*log1p(exp(-d));
    }
   }
  }
  int bits=(1<<n)-1;
  if(bag[bits].tag!=calls)abort();
  double gain=bag[bits].score-origin;
  if(!temp&&gain<1.e-10)return;
  int seq[2*K0+1];seq[0]=0;
  for(int j=n-1;j>=0;j--){
   int i=bag[bits].which;bits^=1<<i;
   seq[2*j+1]=i+i+1;seq[2*j+2]=j+j+2;
  }
  int k=l;auto p=s.p;
  for(int t=0;t<m;t++){
   auto&z=job[seq[rev?m-1-t:t]];
   for(int i=z.at;i<z.to;i++)p[k++]=s.p[i];
  }
  if(!validOrder(p))abort();
  if(p==s.p)return;
  ++joined;
  State q;q.init(p);
  double exact=((q.Gi-s.Gi)*.001*s.invQG-(q.Ei-s.Ei)*.000002-(q.cost-s.cost)*INV_B)/this->unit;
  if(!temp&&abs(exact-gain)>1.e-7)abort();
  if(q.cost<=B&&(temp||q.F()>s.F()+1.e-12)){
   s=q;if(s.F()>BEST_F+1.e-12)++won;
   offerBest(s);
  }
 }
 U64 usedJobs[H0]={1};
 void apply(State&s,RNG&rng,double stop){
  if(N<7)return;
  for(int k=0;elapsed()<stop;k++){
   int i=k%hop;
   if(!i)s=BEST;
   auto [l,r]=select(s,rng);
   solve(s,rng,l,r,rng.range(2),stop,i*2>=hop?0.:bath*(1.-double(i)/hop));
  }
  s=BEST;
 }
