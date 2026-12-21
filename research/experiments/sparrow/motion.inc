struct Motion {
 using Wall=chrono::steady_clock;
 int arm,stage,it;
 struct Summary{
  long tries,ns,propose,launch,finish,pass,links,novel,far,jobs,stable,keep,lastNew,loop;
  double score,window;
 } table[4][9]{};
 int route[505],where[505],tag[505][505]{},time[505][505]{};
 uint32_t seen[16384];double before;
 int debt;
 int next(const State&s,int u)const{return s.pos[u]+1==N?N:s.p[s.pos[u]+1];}
 void sync(const State&s,int total){
  for(int i=0;i<N;i++){where[s.p[i]]=i;route[s.p[i]]=i==N-1?N:s.p[i+1];}
  before=s.F();debt=total;
 }
 int which;
 struct Sample{int a,b,j,x,y;} queue[131072];long start=0,tail=0;
 void test(const State&s,int it,bool rev){
  while(start<tail&&queue[start%131072].j<=it){
   auto &z=queue[start++%131072];auto &c=table[z.a][z.b];++c.stable;
   if(next(s,z.x)==z.y)++c.keep;
  }
  if(rev){
   for(long i=start;i<tail;i++){auto &z=queue[i%131072];swap(z.x,z.y);}
   for(int i=0;i<N;i++)for(int j=0;j<i;j++)swap(tag[i][j],tag[j][i]);
  }
 }
 unsigned h(const State&s){return unsigned((s.Gi*0x875fc256a16a9fedull+s.Ei*0x146b25372f123511ull+s.cost*0x1257ac837fab1bc5ull)>>50);}
 void moved(const State&s,int total,int a,double pressure){
  Summary &u=table[stage][a];u.pass++;u.score+=(s.F()-before)*1.e6;u.window+=(debt-total)*pressure*1.e6;
  unsigned i=h(s);if(seen[i]&&it-int(seen[i])<16384)u.loop++;seen[i]=it;
  for(int i=0;i<N;i++){
   int x=s.p[i],y=i+1==N?N:s.p[i+1];
   u.jobs+=abs(where[x]-i);u.far+=abs(where[x]-i)>16;
   if(y!=route[x]&&y!=N){
    ++u.links;
    if(!tag[x][y]){++u.novel;tag[x][y]=stage*9+a+1;}
    if(tail-start<131071)queue[tail++%131072]={stage,a,it+65536,x,y};
   }
   where[x]=i;route[x]=y;
  }
  before=s.F();debt=total;
 }
 void finish(const State&s){
  for(int i=1;i<N;i++){
   int id=tag[s.p[i-1]][s.p[i]]-1;
   if(id>=0)table[id/9][id%9].lastNew++;
  }
  for(int i=0;i<4;i++)for(int k=0;k<9;k++){
   auto &u=table[i][k];if(!u.tries&&!u.pass)continue;
   fprintf(stderr,"%d,%d,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%ld,%.2f,%.2f\n",i,k,u.tries,u.ns,u.propose,u.launch,u.finish,u.pass,u.links,u.novel,u.far,u.jobs,u.stable,u.keep,u.lastNew,u.loop,u.score,u.window);
  }
 }
 struct Run{
  Wall::time_point t;bool take;
  Run(int it);
  ~Run();
 };
 Summary&cur(){return table[stage][arm];}
} mt;
Motion::Run::Run(int it){mt.it=it;mt.arm=0;take=((it*0x1fe3b913u)>>26)==0;if(take)t=Wall::now();}
Motion::Run::~Run(){++mt.cur().tries;if(take)mt.cur().ns+=64*chrono::duration_cast<chrono::nanoseconds>(Wall::now()-t).count();}
