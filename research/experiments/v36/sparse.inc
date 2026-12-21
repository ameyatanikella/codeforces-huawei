struct Cascade{
 static constexpr int M=9,K=24,H=32768,W=512;
 struct Line{
  uint64_t used[8];
  unsigned hash;
  int last,groups,due,left[M],right[M];
  double value;
  bool got(int i)const{return used[i>>6]>>(i&63)&1;}
 };
 struct Pick{
  int src,job;
  unsigned hash;
  double value,key;
  bool operator<(const Pick&b)const{return key>b.key;}
 };
 struct Back{short parent,id;};
 int width=atoi(envs("WIDTH","32")),cap=atoi(envs("CAP","4")),degree=atoi(envs("DEG","10"));
 int length=atoi(envs("LEN","120")),randomize=atoi(envs("RANDOM","1"));
 double toll=atof(envs("TOLL",".16")),jitter=atof(envs("JITTER",".11")),discount=atof(envs("DISC",".35"));
 double local=atof(envs("LOCAL",".16")),focus=atof(envs("FOCUS",".6")),blend=atof(envs("BLEND",".64"));
 int generation=0;ll visits=0,legal=0,joins=0,won=0,total=0;
 unsigned key[505];int label[H]={},where[H],due[505],list[505][K],nl[505];
 Line active[W],other[W];
 Pick pool[W*36];
 double share[505],slope,unit;
 Back path[505][W];
 int start[505],ranks[505];
 Cascade(){
  RNG r(135531);for(int i=0;i<=N;i++)key[i]=(unsigned)r.next();
 }
 inline double w(int a,int b)const{
  uint32_t v=junction[a][b];return slope*(v&524287)-.000002*(v>>19);
 }
 void make(const State&s,int l,int r,RNG&rng){
  slope=s.invQG*.001;
  unit=.001+38*min(.01,s.invQG);
  int prev=l?s.p[l-1]:N;
  for(int k=l;k<=r;k++){
   int v=k<r?(s.p[k]):(r==N?N:s.p[r]);
   double a=w(prev,v);
   share[prev]=prev==N||v==N?a*.5:blend*res[prev]+(1-blend)*.5*(a+res[prev]-bid[v]);
   if(k<r)due[k-l]=k;
   prev=v;
  }
  sort(due,due+r-l, [&](int i,int j){return hi[s.p[i]]<hi[s.p[j]];});
  double locality=local*unit,limit=focus*unit;
  for(int k=l-1;k<r;k++){
   int u=k<0?N:s.p[k];nl[u]=0;
   if(u==N)continue;
   double score[K];
   auto add=[&](int i){
    int v=s.p[i];if(k==i||i==k+1||!canBeAdj(u,v))return;
    int a=i?s.p[i-1]:N;
    double d=abs(k+1-i);
    double z=w(u,v)+share[a]-w(a,v)-locality*d/40-limit*min(.55,.08*WindowPenalty::distance(v,k+1));
    int n=nl[u];if(n>=degree&&score[degree-1]>=z)return;
    int t=min(n,degree-1);
    while(t&&score[t-1]<z)score[t]=score[t-1],list[u][t]=list[u][t-1],t--;
    score[t]=z;list[u][t]=i;nl[u]=min(degree,n+1);
   };
   if(r-l<150)for(int i=l;i<r;i++)add(i);
   else for(int v:preferred[u])if(s.pos[v]>=l&&s.pos[v]<r)add(s.pos[v]);
  }
 }
 void run(State&s,RNG&rng,double stop,int l,int r){
  make(s,l,r,rng);
  double cost=INV_B,ev=toll*unit,noise=jitter*unit;
  if(randomize)ev*=2.*rng.uni(),noise*=1.7*rng.uni();
  Line*x=active,*y=other;
  x[0]={};x[0].last=l?s.p[l-1]:N;x[0].groups=1;x[0].left[0]=l;x[0].right[0]=r;
  int n=1,best=-1,ix=0;double high=1.e-12;
  for(int k=l;k<r&&n;k++){
   if(!(k&7)&&elapsed()>=stop)break;
   int count=0;generation++;
   for(int j=0;j<n;j++){
    Line&t=x[j];int u=t.last;
    while(t.due<r-l&&t.got(due[t.due]))t.due++;
    if(t.due>=r-l)continue;
    int must=due[t.due],expire=hi[s.p[must]];
    if(expire<k)continue;
    auto add=[&](int i){
     int a=i?s.p[i-1]:N,v=s.p[i];
     if(lo[v]>k||hi[v]<k||t.got(i))return;
     int h=0;ll o=0,p=0;
     while(h<t.groups&&i>=t.right[h]){
      o+=s.PO[t.right[h]]-s.PO[t.left[h]];p+=s.PP[t.right[h]]-s.PP[t.left[h]];h++;
     }
     if(h==t.groups)return;
     int g=t.groups+(i!=t.left[h])-(i+1==t.right[h]);if(g>cap)return;
     o+=s.PO[i]-s.PO[t.left[h]];p+=s.PP[i]-s.PP[t.left[h]];
     for(int z:pred[v])if(s.pos[z]>=l&&!t.got(s.pos[z]))return;
     legal++;
     ll c=O[v]*p-PIN[v]*o;
     double d=t.value-c*cost;
     if(u!=a)d+=w(u,v)-w(a,v)+share[a]-share[u];
     double f=d-ev*(g-1)-discount*unit*(i>k?min(80,i-k)*.01:0);
     unsigned z=t.hash^key[i],hh=z+key[v]*125891u;
     int b=hh>>(32-15);
     if(label[b]==generation&&pool[where[b]].hash==z&&pool[where[b]].job==i){
      Pick&q=pool[where[b]];if(d<=q.value)return;
      q.src=j;q.key+=d-q.value;q.value=d;return;
     }
     f+=noise*shock[rng.next()&65535];
     label[b]=generation;where[b]=count;
     pool[count++]={j,i,z,d,f};
    };
    if(expire==k){add(must);continue;}
    for(int z=0;z<t.groups;z++)add(t.left[z]);
    for(int z=0;z<nl[u];z++)add(list[u][z]);
    if(t.groups&&t.right[0]>t.left[0]+1)add(t.left[0]+1);
   }
   visits+=n;
   if(!count)break;
   n=min(count,width);
   if(n<count)nth_element(pool,pool+n,pool+count);
   for(int j=0;j<n;j++){
    auto q=pool[j];auto&src=x[q.src];
    int i=q.job,v=s.p[i];
    path[k][j]={(short)q.src,(short)v};
    Line&t=y[j];t=src;
    t.value=q.value;t.last=v;t.hash=q.hash;
    t.used[i>>6]|=1ull<<(i&63);
    int h=0;while(t.right[h]<=i)h++;
    int a=t.left[h],b=t.right[h];
    if(i==a){
     if(++t.left[h]==b){for(int w=h+1;w<t.groups;w++)t.left[w-1]=t.left[w],t.right[w-1]=t.right[w];--t.groups;}
    }else if(i+1==b)t.right[h]--;
    else{
     for(int w=t.groups-1;w>h;w--)t.left[w+1]=t.left[w],t.right[w+1]=t.right[w];
     t.right[h]=i;t.left[h+1]=i+1;t.right[h+1]=b;++t.groups;
    }
    if(!t.groups||(t.groups==1&&t.left[0]==k+1)){
     int after=k+1==N?N:s.p[k+1];int prev=s.p[k];
     double z=t.value+w(v,after)-w(prev,after)+share[prev]-share[v];joins++;
     if(z>high)high=z,best=k,ix=j;
    }
   }
   swap(x,y);
  }
  total++;
  if(best>=0){
   auto q=s.p;
   for(int i=best;i>=l;i--){auto p=path[i][ix];q[i]=p.id;ix=p.parent;}
   if(!validOrder(q))abort();
   if(fullCost(q)<=B&&scoreF(q)>s.F()+1e-12){s.init(q);offerBest(s);won++;}
  }
 }
 void apply(State&s,RNG&rng,double stop){
  while(elapsed()<stop){
   int span=min(N,max(4,length/2+rng.range(length))),l=rng.range(N-span+1);
   if(rng.range(4)==0)l=rng.range(2)?0:N-span;
   run(s,rng,stop,l,l+span);
  }
 }
};
