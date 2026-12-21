// A second prefix DP that jumps two ranks. If the two endpoints of a
// jump are known order ideals the intermediate one need never have
// been visited. The missing pair is recovered from its first two sums,
// with a separate fingerprint and final legality check on the answer.
struct Hop{
 using Word=uint64_t;
 static constexpr int M=Trellis::M,K=12288,G=4096;
 struct StateKey{Word key,colors;ll bill;int head;};
 struct Step{short first,last,prev;};
 struct Node{int last,next;double val;};
 struct Index{
  StateKey groups[M+1];
  short bucket[8192],start[3][G],next[3][M+1];
  Node list[K+1];
  int cnt,used;
  void init(){
   cnt=used=0;memset(bucket,0,sizeof bucket);memset(start,0,sizeof start);
  }
  int add(Word x,Word y,ll sum){
   int h=x*0x9e3779b97f4a7c15ULL>>51;
   while(bucket[h]&&groups[bucket[h]].key!=x)h=(h+1)&8191;
   if(int z=bucket[h])return z;
   int k=bucket[h]=++cnt;
   groups[k]={x,y,sum,0};
   for(int j=0;j<3;j++){
    auto &r=start[j][(y>>(12*j))&4095];
    next[j][k]=r;r=k;
   }
   return k;
  }
 } sets[2];
 Step path[505][K+1];
 Word key[505],tag[505],bits[M],sig[M];
 ll sum[M];
 short root[251001],by[M];
 int mode=0,times=0,wins=0,finished=0,supplement=0,spans=0;
 double gap=0,spent=0,base=0,adv=0,added=0,more=0;
 ll tries=0,pairs=0,arrivals=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  RNG r(99721531);
  for(int i=0;i<N;i++){
   key[i]=(r.next()<<29)+(i*i*1024+i);
   tag[i]=(r.next()&4095)<<(12*(i%3));
   root[i*i]=i;
  }
 }
 void run(State&s,double stop,int count,int shift,double price=1.){
  int off=max(0,net.n-count),rows=net.n+1-off;
  auto p=net.p+off;
  copy_n(s.p.data(),N,net.p[net.n]);
  fill_n(bits,rows,0);fill_n(sig,rows,0);fill_n(sum,rows,0);
  Index*x=sets,*y=sets+1;
  x->init();
  int start=x->add(0,0,0);
  x->groups[start].head=x->used=1;x->list[1]={N,0,0.};
  auto reward=[&](int a,int b){uint32_t t=junction[a][b];return (t&524287)*.001*s.invQG-(t>>19)*.000002;};
  double best=1.e-12,standard=0.,fee=INV_B*price;
  int end=-1,arg=-1;
  for(int k=0;k<N;){
   if(elapsed()>stop)break;
   int n=(!k&&shift)||k+1==N?1:2;
   int f=k+n-1,old=k?s.p[k-1]:N,last=s.p[f],tail=f+1<N?s.p[f+1]:N;
   y->init();
   for(int t=k;t<=f;t++){
    int v=s.p[t];
    standard+=reward(old,v)-s.PO[t]*PIN[v]*fee;
    old=v;
   }
   for(int j=0;j<rows;j++){
    for(int a=k;a<=f;a++){
     int v=p[j][a];bits[j]+=key[v];sig[j]^=tag[v];sum[j]+=O[v];
    }
    by[j]=y->add(bits[j],sig[j],sum[j]);
   }
   for(int h=1;h<=x->cnt;h++){
    const auto &u=x->groups[h];
    if(!u.head)continue;
    for(int b=0;b<3;b++)for(int z=y->start[b][(u.colors>>(12*b))&4095];z;z=y->next[b][z]){
     auto &v=y->groups[z];
     Word check=u.colors^v.colors;
     if((b&&!(check&4095))||(b>1&&!(check&(4095ULL<<12))))continue;
     ++tries;
     Word d=v.key-u.key;
     int a=d&1023,j=N;
     if(n==1){
      if(a>=N||key[a]!=d)continue;
     }else{
      int square=2*int(d>>10&524287)-a*a;
      if(unsigned(square)>250000u)continue;
      int dist=root[square];
      if(!dist||dist>a)continue;
      j=(a+dist)>>1;a-=j;
      if(j>=N||key[a]+key[j]!=d)continue;
     }
     ++pairs;
     auto relax=[&](int r,int t){
      if(lo[r]>k||hi[r]<k)return;
      if(n==2&&(lo[t]>f||hi[t]<f||isAnc(r,t)))return;
      double val=-1.e50;int pred=0;
      for(int i=u.head;i;i=x->list[i].next){
       const auto &e=x->list[i];
       double g=e.val+reward(e.last,r);
       if(g>val)val=g,pred=i;
      }
      val-=u.bill*PIN[r]*fee;
      if(n==2)val+=reward(r,t)-(u.bill+O[r])*PIN[t]*fee;
      ++arrivals;
      int at=v.head;
      for(;at;at=y->list[at].next)if(y->list[at].last==t)break;
      if(!at){
       if(y->used==K)return;
       at=++y->used;
       y->list[at]={t,v.head,val};v.head=at;
      }else if(val>y->list[at].val)y->list[at].val=val;
      else return;
      path[f][at]={(short)r,(short)t,(short)pred};
      if(z==by[rows-1]){
       double gain=val-standard+reward(t,tail)-reward(last,tail);
       if(gain>best)best=gain,end=f,arg=at;
      }
     };
     if(n==1)relax(a,a);
     else{relax(a,j);relax(j,a);}
    }
   }
   if(!y->used)break;
   k+=n;swap(x,y);
   if(k==N)finished++;
  }
  if(end<0)return;
  auto route=s.p;
  for(int k=end;k>=0;){
   auto m=path[k][arg];route[k--]=m.last;
   if(m.first!=m.last)route[k--]=m.first;
   arg=m.prev;
  }
  bool valid=validOrder(route);
  if(mode&32768){
   if(!valid)abort();
   ll g,e;fullGEi(route,g,e);
   double d=(g-s.Gi)*.001*s.invQG-(e-s.Ei)*.000002-(fullCost(route)-s.cost)*fee;
   if(abs(d-best)>1.e-8)abort();
  }
  if(valid&&fullCost(route)<=B&&scoreF(route)>s.F()+1.e-12)s.init(route);
 }
 void solve(State&s,double limit,int offset){
  if(mode&1048576){net.solve(s,limit,offset);return;}
  int count=mode&1?220:mode&2?1260:mode&4?100:510;
  bool combine=mode&16,only=mode&32;
  if(!offset&&!(mode&64)){net.solve(s,limit,offset);return;}
  if((mode&128)&&offset){net.solve(s,limit,offset);return;}
  State a=s,b=s;
  if(!only||combine)net.solve(a,limit,offset);
  double t0=elapsed();
  double deadline=min(limit,t0+(mode&256?.003:mode&512?.05:.014));
  if(combine)b=a;
  int shift=mode&1024?0:mode&2048?1:times&1;
  run(b,deadline,count,shift);
  if((mode&8)&&elapsed()<deadline)run(b,deadline,count,!shift);
  ++times;spent+=elapsed()-t0;
  double scale=100*exp(s.F())/U;
  auto change=[&](const State&v){return scale*expm1(v.F()-s.F());};
  base+=change(a);adv+=change(b);
  wins+=b.F()>s.F()+1.e-12;
  supplement+=b.F()>a.F()+1.e-12;
  added+=max(0.,change(b)-change(a));
  if(b.F()>a.F()+1.e-12||only){s=b;offerBest(s);}
  else s=a;
 }
 void show(){
  fprintf(stderr,"hop %d %d %d %d %.7f %.7f %.7f %.7f %lld %lld %lld\n",times,wins,finished,supplement,spent,base,adv,added,tries,pairs,arrivals);
 }
} hop;
