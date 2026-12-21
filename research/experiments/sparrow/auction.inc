// Sample a live block with high excess bill. Compute savings relative to
// legal insertion slots first. Link quality is charged on the real move.
struct Auction{
 int mode=0,count=0,head[505],demand[505];
 double urge[505],strength;
 struct Job{short u,v;int gap;float key;};
 Job offer[505];
 void init(){mode=atoi(envs("MODE","0"));strength=0;count=0;}
 void inspect(const State&s,double phase,double scale){
  if(phase<(mode&1?.02:mode&2?.49:.18)||phase>.956){count=0;return;}
  strength=clamp((.967-phase)*14.,0.,1.);
  int len=mode&4?1:mode&8?8:4;
  for(int a=0;a<N;a++){
   int at=a,until=a+1;
   double best=-1e3,first=0.;
   int bot=0,top=N-1,root=0,end=N;
   for(int z=0;z<len&&a+z<N;z++){
    int j=a+z,b=j+1,v=s.p[j];
    bot=max(bot,lo[v]-z);top=min(top,hi[v]-z);
    for(int p:pred[v])if(s.pos[p]<a)root=max(root,s.pos[p]+1);
    end=N;
    if(!(mode&16))for(int k=a;k<b;k++)for(int x:succ[s.p[k]])if(s.pos[x]>=b)end=min(end,s.pos[x]);
    int l=max(root,bot),h=min(end-(b-a),top);
    if(l>h)continue;
    double oc=(s.PO[b]-s.PO[a])*INV_B/scale,pc=(s.PP[b]-s.PP[a])*INV_B/scale;
    double key=0;int pos=a;
    int step=1+(h-l)/(mode&32?40:12);
    auto check=[&](int r){
     int k=r<=a?r:r+(b-a);
     double delta=(s.PP[k]-s.PP[a])*oc-(s.PO[k]-s.PO[a])*pc;
     if(delta>key)pos=k,key=delta;
    };
    for(int k=l;k<h;k+=step)check(k);
    check(h);
    if(z==0)first=key;
    key-=.019*z;
    if(key>best)best=key,at=pos,until=b;
   }
   urge[s.p[a]]=clamp(mode&64?first:best,0.,.68);
   offer[a]={short(s.p[a]),short(s.p[until-1]),at,float(best)};
  }
  count=max(3,N/(mode&128?24:mode&256?4:10));
  nth_element(offer,offer+count,offer+N,[](const Job&x,const Job&y){return x.key>y.key;});
  while(count&&offer[count-1].key<.003)count--;
 }
 bool draw(const State&s,RNG&r,Move&m){
  uint64_t q=r.next();
  auto&job=offer[(unsigned(q)*uint64_t(count))>>32];
  int a=s.pos[job.u],b=s.pos[job.v]+1;
  if(a>=b||b-a>10)return false;
  int k=-1;
  int radius=mode&512?18:mode&1024?94:46;
  if(mode&2048&&(q&7)==0)k=clamp(job.gap+int((q>>24&255)*(2*radius+1)>>8)-radius,0,N);
  else{
   double best=-1e6;
   int loops=mode&4096?2:mode&8192?10:5;
   for(int t=0;t<loops;t++){
    unsigned x=q>>32;q=q*6364136223846793005ULL+1442695040888963407ULL;
    bool start=x&1;int v=start?job.u:job.v;
    int n=min(start?nr[v]:PREFN[v],(mode&16384)?6:12);
    if(!n)continue;
    int i=int((uint64_t(x)*n)>>32);
    int slot=start?s.pos[invQ[v][i]]+1:s.pos[PREF[v*24+i]&65535];
    if(slot>=a&&slot<=b)continue;
    if(WindowPenalty::distance(job.u,slot-(slot>b?b-a:0))>6)continue;
    double score=-abs(slot-job.gap)*.64/radius-.025*i;
    if(mode&32768){
     int l=s.at(slot-1),h=s.at(slot);
     if(l<0||h<0)continue;
     auto e=[&](int u,int v){return (sv(u,v)*s.invQG-.002*rv(u,v)-res[u]-bid[v]);};
     double u=e(l,job.u),v=e(job.v,h);
     score+=(u+v-e(l,h)-.8*min(0.,min(u,v)))/(.001+38*s.invQG);
    }
    if(score>best)k=slot,best=score;
   }
  }
  if(k<0||(k>=a&&k<=b))return false;
  m.a=min(a,k);m.b=k<a?a:b;m.c=max(b,k)-1;
  deltaBlock(s,m);
  return true;
 }
} auction;
