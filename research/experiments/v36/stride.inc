 struct Jump{double f,z;unsigned key;short pa;unsigned char l,r;};
 struct Step{short pa;unsigned char l,r;};
 static constexpr int Z=1<<17;
 Jump heap[Z];
 Step parent[64][W];
 unsigned digest[M];
 int boundL[M][M],boundH[M][M];
 int steps=atoi(envs("DEPTH","19")),jump=atoi(envs("JUMP","10")),resolve=atoi(envs("END","1"));
 double lag=atof(envs("DRAG",".013")),expose=atof(envs("OPEN","0"));
 void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){
  prepare(s,rng,l,r,rev);
  int m=units;
  Line*x=front,*y=after;
  int n=m;
  Mask all=prefix(m),due=all;unsigned hash=0;
  for(int i=0;i<m;i++){
   int low=0,high=N;
   for(int j=i;j<m;j++){
    boundL[i][j]=low=max(low,job[j].early-pi[j]+pi[i]);
    boundH[i][j]=high=min(high,job[j].late-pi[j]+pi[i]);
   }
   x[i]={Mask{all.a&~prefix(i).a,all.b&~prefix(i).b},due,pi[i],i?i-1:m,hash,0,0};
   due.del(job[i].deadline);digest[i]=hash;hash^=key[i];
  }
  digest[m]=hash;
  double inv=INV_B/unit,ev=fee*(.4+1.2*rng.uni()),eta=noise*1.7*rng.uni(),high=1e-10,low=-1.5;
  int best=-1,bl=-1,br=-1;Step final{};
  for(int h=0;h<steps&&n;h++){
   int num=0;generation++;
   double floor=low-(h?.36:10.);
   for(int j=0;j<n;j++){
    if(!(j&127)&&elapsed()>stop){n=j;break;}
    auto&t=x[j];Mask a=t.rem;
    int w=dueOrder[t.due.first()],expires=job[w].late,at=t.tm;
    if(expires<at)continue;
    int v=t.last,original=v==m?0:v+1;
    Mask heads={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
    int gaps=heads.count(),base=heads.first();
    Mask choices=(heads|job[v].pref)&a;
    if(base+1<m&&a.has(base+1))choices.mark(base+1);
    if(expires==at)choices={},choices.mark(w);
    choices.del(original);
    while(choices){
     int i=choices.pop();auto&z=job[i];int p=at;
     if(z.early>p||z.late<p||(z.pred&a))continue;
     ll os=0,ps=0;
     Mask before=a&prefix(i);
     for(Mask b=before;b;){
      int u=b.first(),e;
      if(u<64){
       U64 bits=(~b.a)&(~0ULL<<u);
       if(bits){e=__builtin_ctzll(bits);b.a&=~0ULL<<e;}else{e=64;b.a=0;}
      }else{U64 bits=(~b.b)&(~0ULL<<(u-64));e=64+__builtin_ctzll(bits);b.b&=~0ULL<<(e-64);}
      ps+=pp[e]-pp[u];os+=po[e]-po[u];
     }
     double score=t.value+value[v][i];
     int g0=gaps+int(i&&a.has(i-1))-1;
     Mask b=a,d=t.due;
     for(int e=i;e<m&&b.has(e)&&e<i+jump;e++){
      auto&q=job[e];
      if(q.early>p||q.late<p||(q.pred&before))break;
      double f=score-(ps*(po[e+1]-po[i])-os*(pp[e+1]-pp[i]))*inv;
      p+=q.len;b.del(e);d.del(q.deadline);
      if(d&&job[dueOrder[d.first()]].late<p)break;
      checked++;
      int g=g0+b.has(e+1);
      if(g>cap)continue;
      if(g<=1){
       int u=m,bound=m;
       if(g)u=b.first(),bound=u+b.count();
       if(!g||(bound==m&&u==e+1)||(resolve&&boundL[u][bound-1]<=p&&p<=boundH[u][bound-1])){
        joined++;
        double cost=f+value[e][u]+(g?value[bound-1][m]:0.);
        if(cost>high)high=cost,best=h,bl=u,br=bound,final={(short)j,(unsigned char)i,(unsigned char)(e+1)};
       }
       if(!g||(bound==m&&u==e+1))continue;
      }
      if(num>=Z)continue;
      int delay=max(0,p-pi[b.first()]);
      double rank=f-ev*g-lag*min(14,delay)+eta*shock[rng.next()&65535];
      if(rank<floor)continue;
      if(expose&&b.has(e+1))rank-=expose*share[e]/unit;
      unsigned code=t.hash^digest[i]^digest[e+1];
      int slot=(code+key[e]*13585u)>>16;
      int index;
      if(tab[slot]==generation&&heap[loc[slot]].key==code&&heap[loc[slot]].r==e+1){
       index=loc[slot];if(f<=heap[index].z)continue;
      }else tab[slot]=generation,loc[slot]=index=num++;
      heap[index]={rank,f,code,(short)j,(unsigned char)i,(unsigned char)(e+1)};
     }
    }
   }
   visits+=n;
   if(elapsed()>stop)break;
   n=min(width,num);
   if(num>n){
    nth_element(heap,heap+n,heap+num,[](auto&a,auto&b){return a.f>b.f;});
    low=heap[n].f;
   }else low=-2.;
   for(int j=0;j<n;j++){
    auto&c=heap[j];auto&t=y[j];t=x[c.pa];t.hash=c.key;t.last=c.r-1;t.value=c.z;
    t.tm+=pi[c.r]-pi[c.l];
    for(int i=c.l;i<c.r;i++)t.rem.del(i),t.due.del(job[i].deadline);
    parent[h][j]={c.pa,c.l,c.r};
   }
   swap(x,y);
  }
  calls++;
  if(best<0)return;
  Step q=final;
  int ids[M],pos=m;
  for(int i=br;i>bl;)ids[--pos]=--i;
  for(int h=best;h>=0;--h){
   for(int i=q.r;i>q.l;)ids[--pos]=--i;
   if(h)q=parent[h-1][q.pa];
  }
  for(int i=q.pa;i>0;)ids[--pos]=--i;
  if(pos)abort();
  auto p=s.p;
  int at=l;
  for(int k=0;k<m;k++){
   auto&z=job[ids[rev?m-1-k:k]];
   for(int j=z.at;j<z.to;j++)p[at++]=s.p[j];
  }
  if(!validOrder(p))abort();
  if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;
 }
