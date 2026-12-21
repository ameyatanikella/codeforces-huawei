 int visits0=atoi(envs("AGREE","12")),relax0=atoi(envs("EXEMPT","2")),mode0=atoi(envs("ENDS","1")),wide0=atoi(envs("WIDE","1"));
 double birth=atof(envs("BORN","0")),death=atof(envs("LAST","1"));
 double bonus=atof(envs("POPULAR",".053")),slots=atof(envs("SLOTS",".037"));
 Mask permitted[M];ll cutCount=0,support=0,attempted=0;
 void intersect(RNG&rng,int m,bool rev){
  Mask must[M],live=prefix(m);
  for(int i=0;i<m;i++)must[i]=prefix(max(0,i-relax0)),permitted[i]=live;
  if(!visits0)return;
  for(int t=0;t<visits0;t++){
   int id=int(birth*net.n)+rng.range(max(1,int((death-birth)*net.n)));Mask done={};
   auto v=net.p[id];
   for(int k=0;k<N;k++){
    int u=v[rev?N-1-k:k],i=own[u];if(i<0)continue;
    if(u==job[i].from)must[i]=must[i]&done;
    if(u==(mode0?job[i].last:job[i].from))done.mark(i);
   }
  }
  for(int i=0;i<m;i++){
   job[i].pred=job[i].pred|must[i];support+=i;cutCount+=must[i].count();
   if(wide0){
    auto b=job[i].pred;while(b)permitted[b.pop()].del(i);
   }
  }
 }
