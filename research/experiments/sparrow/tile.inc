// Insert [c,d) at an earlier position a. Partition [a,c) into
// consecutive tiles. Each tile is either a singleton or a cyclically
// shifted pair of nonempty runs. States ending at the same tile
// boundary have the same agents and output mass, so the only required
// context is the tail of the preceding tile.
struct Tile{
 static constexpr int M=505,H=16,F=131072;
 static constexpr double fail=-1.e7;
 int mode=0,period=0,width=0,reach=0,maxLen=0;
 double start=0,stop=0,limit=0,used=0,sc=0,rel=0;
 int fee[2*H+1][M],pos[M],end0[M][H],take[M][H];
 double next[M][H],pre[M];
 int calls=0,starts=0,possible=0,applied=0,novel=0,beat=0,affects=0;
 ll tested=0,verified=0,leaves=0;
 double gain=0.;
 RNG draw{75493501223ULL};
 void init(double deadline){
  mode=atoi(envs("MODE","0"));
  period=mode&1?1024:mode&2?16384:4096;
  width=mode&4?3:mode&8?10:mode&16?15:6;
  if(mode&32)width=1;
  reach=mode&64?19:mode&128?125:52;
  maxLen=mode&256?1:mode&512?11:5;
  start=mode&1024?.02:mode&2048?.48:mode&4096?.751:.169;
  stop=mode&8192?.73:.976;
  limit=deadline*(mode&16384?.149:mode&32768?.021:.064);
 }
 double earn(int u,int v)const{
  if(u<0||v<0)return 0.;
  unsigned t=junction[u][v];double a=(t&524287)*sc-(t>>19)*.000002;
  if(rel)a+=rel*relief.rebate[u][v];
  return a;
 }
 void report(long it,long ac){
  fprintf(stderr,"tile %ld %ld %d %d %d %d %d %d %d %lld %lld %lld %.6f %.6f\n",it,ac,calls,starts,possible,applied,novel,beat,affects,tested,verified,leaves,gain,used);
 }
 double recompute(const State&s,const WindowPenalty&w,const vector<int>&p,double price,double pressure,int grace){
  int debt=0,r[M];double score=0.;
  for(int j=0;j<N;j++){
   int u=p[j];r[u]=j;
   int z=w.distance(u,j);
   if(z>grace)return fail;
   debt+=w.multiplier[u]*z;
   if(j)score+=earn(p[j-1],u)-earn(s.p[j-1],s.p[j]);
  }
  for(int i=0;i<N;i++)for(int v:succ[i])if(r[i]>=r[v])return fail;
  return score-(fullCost(p)-s.cost)*price*INV_B-pressure*(debt-w.total);
 }
 double brute(const State&s,const WindowPenalty&w,int left,int c,int d,int grace,double price,double pressure){
  vector<int> p=s.p;double top=fail;
  for(int a=left;a<c;a++){
   copy(s.p.begin(),s.p.end(),p.begin());
   copy(s.p.begin()+c,s.p.begin()+d,p.begin()+a);
   auto visit=[&](auto&&self,int i)->void{
    if(i==c){
     leaves++;
     top=max(top,recompute(s,w,p,price,pressure,grace));return;
    }
    int at=i+d-c;
    p[at]=s.p[i];self(self,i+1);
    for(int j=i+2;j<=min(i+width,c);j++)for(int k=i+1;k<j;k++){
     auto t=copy(s.p.begin()+k,s.p.begin()+j,p.begin()+at);
     copy(s.p.begin()+i,s.p.begin()+k,t);
     self(self,j);
    }
   };
   visit(visit,a);
  }
  return top;
 }
 bool solve(State&s,WindowPenalty&w,int c,int d,double price,double pressure,double coin,int grace,bool audit){
  ++calls;
  int low=max(0,c-reach),up=c-1,moved=d-c;
  if(audit)low=max(low,c-8);
  int left=low;
  for(int i=c;i<d;i++){
   int v=s.p[i];
   left=max(left,lo[v]-grace-(i-c));up=min(up,hi[v]+grace-(i-c));
   for(int y:pred[v])if(s.pos[y]<c)left=max(left,s.pos[y]+1);
  }
  sc=s.invQG*.001;rel=mode&65536?relief.strength>0.:0.;
  double expected=audit?brute(s,w,low,c,d,grace,price,pressure):fail;
  if(left>up){
   if(audit&&expected>fail/2)abort();
   return false;
  }
  ++starts;
  // Reference charge and window loss for every uniform shift. The
  // sentinel F exceeds all valid total penalties, even for 500 jobs.
  for(int i=left;i<=c;i++)pre[i]=earn(s.at(i-1),s.at(i));
  if(!w.freeAll)for(int j=1-width;j<width;j++){
   int *row=fee[H+j];row[left]=0;
   for(int i=left;i<c;i++){
    int u=s.p[i],dist=w.distance(u,i+moved+j);
    row[i+1]=row[i]+(dist>grace?F:dist*w.multiplier[u]);
   }
  }
  auto debt=[&](int i,int j,int offset){
   return w.freeAll?0:fee[H+offset][j]-fee[H+offset][i];
  };
  auto bill=[&](int a,int b,int h)->ll{
   return (s.PO[h]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[h]-s.PP[b])*(s.PO[b]-s.PO[a]);
  };
  int tail=s.at(d-1),after=s.at(d);
  for(int gap=0;gap<width&&c-gap>=left;gap++)next[c][gap]=earn(s.at(c-gap-1),after)-pre[c];
  double best=fail,price0=price*INV_B;
  int where=-1,first=-1;
  for(int i=c-1;i>=left;i--){
   int last=min(c,i+width);
   double opt[H];
   int z=debt(i,i+1,0);
   opt[0]=z>=F||next[i+1][0]<fail/2?fail:next[i+1][0]-pressure*z;
   end0[i][0]=i+1;
   for(int k=i+1;k<last;k++){
    double v=fail;int arg=-1;
    int leftCost=debt(k,k+1,i-k);
    if(leftCost<F)for(int j=k+1;j<=last;j++){
     int cost=debt(k,j,i-k);
     if(cost>=F)break;
     cost+=debt(i,k,j-k);
     if(cost>=F||next[j][j-k]<fail/2)continue;
     double x=next[j][j-k]+earn(s.p[j-1],s.p[i])-pre[k]-pressure*cost-price0*bill(i,k,j);
     if(x<=v)continue;
     Move m;m.a=i;m.b=k;m.c=j-1;
     if(!precedenceBlock(s,m))continue;
     v=x;arg=j;
    }
    opt[k-i]=v;end0[i][k-i]=arg;
   }
   auto choose=[&](int u,int&arg){
    double v=fail;arg=-1;
    for(int k=i;k<last;k++)if(opt[k-i]>fail/2){
     double x=earn(u,s.p[k])-pre[i]+opt[k-i];
     if(x>v)v=x,arg=k;
    }
    return v;
   };
   for(int x=0;x<width&&i-x>=left;x++)next[i][x]=choose(s.at(i-x-1),take[i][x]);
   if(i>up)continue;
   ++tested;
   int choice=-1;
   double value=moved?choose(tail,choice):next[i][0];
   if(value<fail/2)continue;
   if(!moved)choice=take[i][0];
   int change=0;
   for(int k=c;k<d;k++){
    int u=s.p[k];
    change+=w.distance(u,k+i-c)*w.multiplier[u];
   }
   if(w.total)change-=w.prefix[d]-w.prefix[i];
   if(moved)value+=earn(s.at(i-1),s.p[c])-earn(tail,after)-price0*bill(i,c,d);
   value-=pressure*change;
   if(value>best)best=value,where=i,first=choice;
  }
  if(audit){
   if(abs(best-expected)>1.e-9){
    fprintf(stderr,"bad dp %.12f %.12f %d %d %d %d %d\n",best,expected,low,left,up,c,d);abort();
   }
   ++verified;
  }
  if(where<0)return false;
  ++possible;
  if(!audit&&best+coin<=0)return false;
  vector<int> p=s.p;
  if(moved)copy(s.p.begin()+c,s.p.begin()+d,p.begin()+where);
  int count=0;
  for(int i=where,k=first;i<c;){
   if(k<i||k>=min(i+width,c))abort();
   int j=end0[i][k-i];
   if(k>=j||j>c)abort();
   auto t=copy(s.p.begin()+k,s.p.begin()+j,p.begin()+i+moved);
   copy(s.p.begin()+i,s.p.begin()+k,t);
   int from=k==i?0:j-k;
   count+=i!=k;
   i=j;
   if(i<c)k=take[i][from];
  }
  if(audit||mode&33554432){
   double check=recompute(s,w,p,price,pressure,grace);
   if(abs(check-best)>1.e-9){
    fprintf(stderr,"bad order %.12f %.12f %d %d %d\n",best,check,where,c,d);abort();
   }
  }
  if(audit||p==s.p)return false;
  State q;q.init(p);
  if(q.cost>B)return false;
  int bad=0;
  if(!w.freeAll)for(int j=0;j<N;j++)bad+=w.multiplier[p[j]]*w.distance(p[j],j);
  double real=q.F()-s.F()-(q.cost-s.cost)*(price-1.)*INV_B-pressure*(bad-w.total);
  if(!bad){
   if(q.F()>BEST_F+1.e-12)beat++;
   offerBest(q);
  }
  if(real+coin<=0.||((mode&131072)&&!count)||mode&262144)return false;
  if(tide.at-tide.full[tide.index(q.cost,q.Gi,q.Ei)]<=32)return false;
  gain+=real;++applied;novel+=count!=0;affects+=count;
  s=std::move(q);w.init(s);w.total=bad;
  if(bad)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  tide.record(s);
  return true;
 }
 bool attempt(State&s,WindowPenalty&w,double phase,double stopAt,double price,double pressure,double temp){
  if(phase<start||phase>=stop||used>=limit*(phase+.14))return false;
  double t=elapsed();
  if(t>=stopAt)return false;
  int c=1+draw.range(N-1);
  if(!(mode&524288)&&BADN&&draw.range(2))c=min(N-1,1+s.pos[BADA[draw.range(BADN)]]);
  int size=draw.range(maxLen)+1;
  if(mode&1048576||(!(mode&2097152)&&draw.range(3)==0))size=coalFwd[s.p[c]];
  int d=(mode&4194304)?c:min(c+size,N);
  double coin=(mode&8388608?0.:mode&16777216?1.8:.72)*coins[draw.next()&4095]*temp;
  int grace=mode&67108864?0:8;
  bool accepted=solve(s,w,c,d,price,pressure,coin,grace,false);
  used+=elapsed()-t;
  return accepted;
 }
 void audit(State&s,RNG&r){
  WindowPenalty w;
  for(int i=0;i<N;i++)w.multiplier[i]=4+r.range(17);
  w.init(s);w.total=0;
  w.freeAll=true;
  for(int i=0;i<N;i++)if(lo[i]||hi[i]!=N-1)w.freeAll=false;
  relief.init();relief.update(s,.6);
  for(int t=0;t<15;t++){
   int c=t==0?1:t==1?N-1:1+r.range(N-1);
   int d=t%5==3?c:t==1?N:min(N,c+1+r.range(9));
   solve(s,w,c,d,.42+.98*r.uni(),.0003*r.uni(),.0,t%3==0?0:8,true);
  }
  report(0,0);
 }
} tile;
