// Unfinished rotations can create more than one open endpoint.
// Rank continuations by their two largest endpoint debts. Only actual
// score changes and exact feasibility enter the final acceptance.
struct Forge{
 int mode=0;
 int old[24][3],newTail[24][3],past[24][3];
 int blocked[505][505],when[505][505];
 int seq=0;
 double rate=.50,loose=.32;
 void start(){
  mode=atoi(envs("MODE","0"));
  rate=mode&2?.81:mode&4?.28:.50;
  loose=mode&8?.16:.36;
 }
 void before(const State&s,const Move&m,int depth){
  int i=depth;
  if(depth==prevDepth)seq++;
  int cuts[3]={m.a,m.b,m.c+1};
  for(int t=0;t<3;t++){
   int k=cuts[t];int u=k?s.p[k-1]:N,v=k<N?s.p[k]:N;
   old[i][t]=u;past[i][t]=v;
   blocked[u][v]=seq;when[u][v]=depth;
   newTail[i][t]=cuts[(t+1)%3]<N?s.p[cuts[(t+1)%3]]:N;
  }
 }
 bool earlier(int u,int v,int depth)const{
  return blocked[u][v]==seq&&when[u][v]>=depth;
 }
} forge;
