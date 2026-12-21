// Reorder an interval using a past priority map of the same chain.
struct Scroll{
 static constexpr int F=256;
 int16_t loc[F][505];
 int period=atoi(envs("FREQ","256")),range=atoi(envs("PASTN","96")),span=atoi(envs("SPAN","34")),mode=atoi(envs("CLASS","0")),depth=0;
 int req=atoi(envs("NEED","3")),arrive=atoi(envs("EACH","16384")),safe=atoi(envs("AUDIT","0"));
 double begin=atof(envs("BEGIN",".28")),end=atof(envs("FIN",".955")),sigma=atof(envs("JOLT","1"));
 ll calls=0,probes=0,wins=0,good=0,changes=0,wins6=0,marked=0;
 void save(const State&s){auto p=loc[depth++&255];for(int i=0;i<N;i++)p[s.p[i]]=i;}
 bool run(State&s,RNG&r,WindowPenalty&w,double pressure,double price,double invT){
  calls++;
  int age=r.range(min(depth,range));
  if(mode&1)age=r.range(age+1);
  auto q=loc[(depth-age-1)&255];
  int mid=r.range(N);bool any=false;
  for(int try0=0;try0<7;try0++){
   int i=r.range(N-1);
   if(q[s.p[i]]>=q[s.p[i+1]]){mid=i;any=true;break;}
  }
  if(!any)return false;
  int half=2+r.range(span);
  int a=max(0,mid-r.range(half)),b=min(N,mid+2+r.range(half));
  int ids[505],rank[505],base=-1,last=-1;
  int dist=mode&2?1+r.range(half):N;
  for(int k=a;k<b;k++){
   int v=s.p[k],p=clamp(int(q[v]),k-dist,k+dist);
   int j=k;while(j>a&&p<rank[j-1])rank[j]=rank[j-1],ids[j]=ids[j-1],--j;
   rank[j]=p;ids[j]=v;
  }
  if(mode&4){
   int hi0=a-1;
   for(int k=a;k<b;k++){
    hi0=max(hi0,s.pos[ids[k]]);
    if(hi0==k){
     if(k<mid)a=k+1;
     else{b=k+1;break;}
    }
   }
  }
  while(a<b&&s.p[a]==ids[a])a++;
  while(a<b&&s.p[b-1]==ids[b-1])b--;
  if(a==b)return false;
  probes++;
  Move m;m.a=a;m.b=a+1;m.c=b-1;
  int pen=-w.before(m),dg=0,de=0,edit=0;
  ll po=s.PO[a],dc=0;
  base=last=a?s.p[a-1]:N;
  for(int k=a;k<=b;k++){
   int t=k<N?s.p[k]:N,u=k<b?ids[k]:t;
   if(last==N?u!=s.p[0]:(s.pos[last]+1<N?s.p[s.pos[last]+1]:N)!=u){
    edit++;
   }
   auto e=junction[last][u],z=junction[base][t];last=u;base=t;
   dg+=int(e&524287)-int(z&524287);de+=int(e>>19)-int(z>>19);
   if(k==b)break;
   int d=WindowPenalty::distance(u,k);if(d>8)return false;pen+=d*w.multiplier[u];
   dc+=(po-s.PO[s.pos[u]])*PIN[u];po+=O[u];
  }
  if(edit<req||s.cost+dc>B)return false;
  double d=dlogqFast(s.G,s.invQG,dg*.001)-.000002*de-price*INV_B*dc-pressure*pen;
  if(d+sigma*coins[r.next()&4095]/invT<=0)return false;
  copy(ids+a,ids+b,s.p.begin()+a);s.rebuild(a,b-1);
  s.cost+=dc;s.Gi+=dg;s.Ei+=de;s.syncGE();w.update(s,m,pen);
  wins++;good+=d>0;changes+=edit;wins6+=edit>=6;
  if(safe){
   int total=0;for(int i=0;i<N;i++){
    int u=s.p[i];total+=w.multiplier[u]*WindowPenalty::distance(u,i);
    for(int a:pred[u])if(s.pos[a]>=i)abort();
   }
   ll g=0,e=0;fullGEi(s.p,g,e);if(g!=s.Gi||e!=s.Ei||s.cost!=fullCost(s.p)||total!=w.total)abort();
  }
  return true;
 }
} scroll;
