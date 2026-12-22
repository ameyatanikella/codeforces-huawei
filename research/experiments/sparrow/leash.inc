// Allow a bounded number of reversed precedence arcs on the walk.
// Swapping adjacent intervals only toggles the arcs crossing that cut.
// Pay for each change, including refunds when a later move fixes it.
struct Leash{
 CONF
 int bad=0,cap=0;bool active=false;
 double price=0,gain=.39;
 State*walk=nullptr;
 DIAG
 int count(const State&s)const{
  int z=0;
  for(int i=0;i<N;i++)for(int t:succ[i])z+=s.pos[i]>s.pos[t];
  return z;
 }
 void sync(const State&s){if(active&&bad)bad=count(s);}
 bool grade(const State&s,Move&m){
  int l=m.a,b=m.b,h=m.c+1,dir=1;
  if(h-b<b-l)dir=-1;
  int a=dir>0?l:b,z=dir>0?b:h,p=dir>0?b:l,q=dir>0?h:b;
  int add=0;
  for(int k=a;k<z;k++){
   int x=s.p[k];
   for(int y:succ[x])if(unsigned(s.pos[y]-p)<unsigned(q-p))add+=dir;
   if(bad||dir<0)for(int y:pred[x])if(unsigned(s.pos[y]-p)<unsigned(q-p))add-=dir;
  }
  m.dv=add;
  CHECK_GRADE
  return bad+add<=cap;
 }
 void set(State&s,WindowPenalty&w,double f,double unit){
  if(!mode)return;
  if(f>=(mode&16?.67:mode&32?.941:.856)){
   if(active&&bad){
    auto q=repairToward(s.p);
    if(validOrder(q)&&fullCost(q)<=B)s.init(q);else s=BEST;
    w.init(s);w.total=0;
    CLOSE
   }
   bad=cap=0;active=false;price=0.;
   return;
  }
  if(f<(mode&8?.34:.045))return;
  active=true;walk=&s;
  double scale=mode&2?.25:mode&4?2.6:1.;
  double goal=max(.15,N*.006*scale)*min(1.,max(.04,(.82-f)*4.));
  cap=max(1,int(.5+scale*N*.021));
  gain=clamp(gain*exp(.08*clamp((bad-goal)/(goal+.5),-.55,1.8)),.018,1.48);
  price=unit*(mode&64?.29:mode&128?.62:gain);
  if(f>.70)price+=unit*(f-.70)*(mode&32?4.:6.);
  SAMPLE
 }
 bool heal(const State&s,Move&m,RNG&r){
  if(!bad||(mode&256))return false;
  int p=r.range(N);
  for(int i=0;i<N;i++){
   int v=s.p[p];
   for(int u:pred[v])if(s.pos[u]>p){
    int j=s.pos[u],k=1+r.range(4);m.type=0;
    if(r.range(2))m.a=p,m.b=max(p+1,j+1-k),m.c=j;
    else m.a=p,m.b=min(j,p+k),m.c=j;
    deltaBlock(s,m);
    HEAL
    return true;
   }
   if(++p==N)p=0;
  }
  return false;
 }
 void project(const State&s,int16_t*dst){
  if(!bad){copy_n(s.p.data(),N,dst);return;}
  // Preserve the prefixes up to a missing predecessor. Before writing
  // its dependent, recursively supply only the required missing jobs.
  bool seen[505]={};int t=0;
  auto emit=[&](auto&&self,int v)->void{
   if(seen[v])return;
   seen[v]=true;
   for(int u:pred[v])self(self,u);
   dst[t++]=v;
  };
  for(int v:s.p)emit(emit,v);
  CHECK_PROJECT
 }
} leash;
