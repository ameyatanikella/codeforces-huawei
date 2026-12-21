// Record the single dependency contradicted by a root rotation. All
// subsequent rotations still reject any forward arc that would be reversed.
// The sole remaining obligation can therefore be tested by two positions.
struct Latch {
 int mode=0;
 int tail=-1,head=-1;
 RNG r{704791537};
 long long asked=0,opened=0,deep=0,paid=0,attempts=0,direct=0,later=0,continued=0,checks=0;
 void show(long it,long ac){
  fprintf(stderr,"latch %d %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",mode,it,ac,asked,opened,deep,paid,attempts,direct,later,continued,checks);
 }
 void check(const State&s,const WindowPenalty&w,bool closed){
  State c;c.init(s.p);int bad=0,z=0;
  if(s.cost!=c.cost||s.pos!=c.pos||s.PO!=c.PO||s.PP!=c.PP||s.Ei!=c.Ei||s.Gi!=c.Gi)abort();
  for(int i=0;i<N;i++){
   int u=s.p[i];
   int x=w.distance(u,i);
   if(x>8||x*w.multiplier[u]!=w.D[i])abort();
   z+=w.D[i];
   for(int v:succ[u])if(s.pos[v]<=i){
    ++bad;if(u!=tail||v!=head)abort();
   }
  }
  if(bad!=int(!closed)||z!=w.total)abort();
  ++checks;
 }
 bool start(const State&s,const Move&m,bool missed,double f){
  if(!mode||f<(mode&16?.33:.042)||f>(mode&32?.79:.97))return false;
  if((missed?(mode&4):(mode&8))||r.range(16)>=(mode&1?16:mode&2?1:4))return false;
  ++asked;
  int a=m.a,b=m.b,c=m.c+1;
  bool left=b-a<c-b;
  int x=-1,y=-1;
  for(int k=left?a:b;k<(left?b:c);k++){
   int u=s.p[k];
   for(int v:(left?succ[u]:pred[u])){
    int j=s.pos[v];
    if(left?(j<b||j>=c):(j<a||j>=b))continue;
    if(x>=0)return false;
    x=left?u:v;y=left?v:u;
   }
  }
  if(x<0)return false;
  ++opened;
  tail=x;head=y;return true;
 }
 bool owed(const State&s)const{return tail>=0&&s.pos[tail]>s.pos[head];}
 bool seals(const State&s,int a,int b,int c)const{
  int x=s.pos[head],y=s.pos[tail];
  return a<=x&&x<b&&b<=y&&y<c;
 }
 // With an obligation held open, the first block needs the head and
 // the second the tail. Try a few choices on each side of the crossing.
 bool close(State&s,WindowPenalty&w,int depth,double room,double price,double pressure){
  int a=s.pos[head],d=s.pos[tail]+1;
  if(mode&64)return false;
  if((mode&128)&&depth==prevDepth)return false;
  if((mode&256)&&depth&&((prevDepth-depth)&1))return false;
  auto no=[](int){return false;};
  ++attempts;
  Move best;double high=0;int debt=0;
  auto offer=[&](int i,int j,int k){
   if(i<0||k>N||j<=a||j>=d)return;
   Move m;m.a=i;m.b=j;m.c=k-1;deltaBlock(s,m);
   double gain=room+deltaF(s,m,1,price)+relief.add(s,m);
   int old=w.before(m);
   if(gain+pressure*old<=high)return;
   int diff=w.delta(s,m,old,no);
   gain-=pressure*diff;
   if(diff==w.forbidden||gain<=high||!precedenceBlock(s,m)||tide.avoid(s,m,gain))return;
   array<ll,3> key{s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi};
   for(int x=depth;x<=prevDepth;x++)if(oldKey[x]==key)return;
   best=m;high=gain;debt=diff;
  };
  int t=mode&512?1:mode&1024?3:2;
  for(int j=0;j<t;j++){
   offer(a,a+1,d+j);
   if(d-a>2||j)offer(a-j,d-1,d);
   if(j){
    offer(a,a+j+1,d);offer(a,d-1-j,d);
   }
  }
  if((mode&2048)&&d-a>=4){
   int q=(a+d)/2;
   offer(a,q,d);offer(a-1,q,d);offer(a,q,d+1);
  }
  if(!best.b)return false;
  turn(s,w,best,debt);
  ++direct;later+=depth<prevDepth;
  return true;
 }
} latch;
