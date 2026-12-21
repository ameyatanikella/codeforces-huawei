 Mask endOut[M],endIn[M];
 int kind0=atoi(envs("FLAGS","3"));
 double fine=atof(envs("FINE",".19")),maxDebt=atof(envs("MAXD","9000"));
 double level=atof(envs("LEVEL",".19")),affinity=atof(envs("ARC",".079")),tedge=atof(envs("MOVE",".35"));
 void support(bool rev){
  int m=units;
  for(int i=0;i<=m;i++)endOut[i]=endIn[i]={};
  for(int i=0;i<=m;i++){
   int u=job[i].last,h=i==m?0:i+1;
   for(int j=0;j<=m;j++)if(i!=j){
    int v=job[j].from;
    if(i<m&&j<m&&job[i].pred.has(j))continue;
    if(u<N&&v<N&&!(rev?canBeAdj(v,u):canBeAdj(u,v)))continue;
    double pop=rev?net.byArc[v][u]:net.byArc[u][v];
    double dist=abs(pi[h]-pi[j])*.01;
    if(h==j||pop>=affinity||value[i][j]>=tedge*dist-level)endOut[i].mark(j),endIn[j].mark(i);
   }
  }
 }
 double liability(Mask a,int i,int m){
  int missed=0;
  if(kind0&1){
   Mask h={a.a&~(a.a<<1),a.b&~((a.b<<1)|(a.a>>63))};
   if(!a.has(m-1))h.mark(m);
   int force=0;
   while(h){
    int j=h.pop();auto&x=endIn[j];
    if(!(x&a)){
     if(!x.has(i)||j==m)++missed;
     else if(force++)++missed;
    }
   }
  }
  if(kind0&2){
   Mask h={a.a&~((a.a>>1)|(a.b<<63)),a.b&~(a.b>>1)};
   h.del(m-1);h.mark(i);
   int force=0;
   while(h){
    int k=h.pop();auto&x=endOut[k];
    if(!(x&a)){
     if(!x.has(m)||k==i)++missed;
     else if(force++)++missed;
    }
   }
  }
  return missed;
 }
