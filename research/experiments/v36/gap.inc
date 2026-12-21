// Link repair proposals keyed by observed displacement, independent of
// any assumption that saved routes were feasible.
struct Recall{
 struct Snap{short next[505],pos[505];};
 struct Pair{short u,v,d;};
 Snap prior[128];Pair sampled[4096];
 int n=0,week=0;
 int ntry=atoi(envs("BIAS","2")),length=atoi(envs("BACK","16")),period=atoi(envs("EVERY","8192")),mode=atoi(envs("SLOT","0")),copies=atoi(envs("COPY","1"));
 ll total=0,aligned=0,cnt=0;
 void update(const State&s,RNG&r){
  n=0;
  if(week)for(int h=0;h<copies;h++){
   int k=1+r.range(min(length,week));
   auto &t=prior[(week-k)&127];
   for(int u=0;u<N;u++){
    int v=t.next[u];if(v<0)continue;
    int i=s.pos[u]+1,j=s.pos[v];
    if(i==j)continue;
    int a=min(i,j),b=max(i,j);
    int pt=a+r.range(b-a);
    int d=t.pos[s.p[pt]]-pt;
    if(mode==2||mode==3){
     int w=(r.s>>60)&1?a:b-1;
     d=t.pos[s.p[w]]-w;
    }
    if(!d&&(mode==1||mode==3))continue;
    if(mode==4)d=0;
    sampled[n++]={(short)u,(short)v,(short)d};
   }
  }
  auto&t=prior[week++&127];for(int i=0;i<N;i++)t.next[s.p[i]]=s.at(i+1),t.pos[s.p[i]]=i;
  total+=n;
 }
 bool draw(const State&s,RNG&r,Move&m){
  ++cnt;
  auto [u,v,d]=sampled[r.range(n)];int i=s.pos[u]+1,j=s.pos[v];
  if(i==j||i==j+1)return false;
  // If the section between i and j shifted in the saved route by
  // d, there is a unique third cut consistent with that shift.
  int a=min(i,j),b=max(i,j),k;
  if(!d||((r.s>>4&3)==0)){
   int h=1+int(r.s>>32&3);
   if(r.s&256)h=1;
   d=(r.s&1)?h:-h;
  }else ++aligned;
  if(i<j)k=d>0?j+d:i+d;
  else k=d>0?i-d:j-d;
  if(k<0||k>N||k==a||k==b||(i>j&&(k<=a||k>=b)))return false;
  m.a=min(a,k);m.c=max(b,k)-1;m.b=a+b+k-m.a-m.c-1;deltaBlock(s,m);
  return true;
 }
} recall;
