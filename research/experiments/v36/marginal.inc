// Optimum prefix and suffix on a restricted graph of order ideals.
 struct Step{
  double ahead,after,pay;
  int job,head,peer,next,prev,link;
 };
 struct Cell{U64 key;int first,last;};
 static constexpr int Z=1<<20,D=1<<18;
 Step e[Z];
 Cell graph[D];
 int cut[506],used=0,prev=0,here=1;
 bool complete=false;
 double slope0,best0,unit0;
 float favorite[505][505],nearby[505][505];
 double space=atof(envs("TEMP",".18"));
 double arc(int a,int b)const{
  auto h=junction[a][b];
  return (h&524287)*slope0-(h>>19)*.000002;
 }
 Cell&at(U64 key){return graph[(key*0xbf58476d1ce4e5b9ULL)>>46];}
 void begin(const State&s){
  e[0]={0,-1e30,0,N,-1,-1,-1,-1,-1};used=1;
  prev=0;here=1;cut[0]=1;complete=false;
  slope0=.001*s.invQG;unit0=.001+38*min(.01,s.invQG);
 }
 void reverseDP(){
  if(used>=Z)return;
  for(int i=cut[N-1];i<cut[N];i++)e[i].after=0;
  for(int i=used-1;i>=1;--i){
   auto&c=e[i];
   if(c.after<-1e10)continue;
   for(int j=c.head;j>=0;j=e[j].peer){
    auto&r=e[j];double f=c.after-c.pay+arc(r.job,c.job);
    if(f>r.after)r.after=f,r.next=i;
   }
  }
  best0=e[0].after;
  if(best0<-1e10)return;
  complete=true;
  double g=1./(space*unit0);
  auto put=[&](float&entry,double score){
   double rel=(score-best0)*g;if(rel>-6)entry=max(entry,float(exp(min(.0,rel))));
  };
  for(int k=0;k<N;k++)for(int i=cut[k];i<cut[k+1];i++){
   auto&c=e[i];if(c.after<-1e10)continue;
   put(nearby[k][c.job],c.ahead+c.after);
   for(int j=c.head;j>=0;j=e[j].peer){
    auto&r=e[j];
    put(favorite[r.job][c.job],r.ahead+c.after-c.pay+arc(r.job,c.job));
   }
  }
 }
