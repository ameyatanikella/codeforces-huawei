// Project older priority orders onto the current job set. When a job is
// assigned, only those queues with this head need to skip used entries.
static constexpr int P=32;
int views=atoi(envs("VIEWS","12")),source=atoi(envs("SOURCE","1")),tailP=atoi(envs("PCT","90"));
double direct=atof(envs("PRIORITY",".034")),structural=atof(envs("POPULAR",".026"));
double slots=atof(envs("SLOTS","0")),always=atof(envs("GUIDE","1"));
struct Heads{Mask offered;unsigned char current[P];};
Heads queue0[W],queue1[W];
unsigned char successor[P][M];
float known[M][M],placement[505][M];
void reset(Heads&start,int m,RNG&rng,bool rev,int l,int r){
 start.offered={};
 for(int h=0;h<views;h++){
  int row=net.n-1-rng.range(max(1,net.n*tailP/100)),now=m;
  for(int i=N-1;i>=0;--i){
   int u=net.p[row][rev?N-1-i:i],j=own[u];
   if(j>=0&&job[j].from==u)successor[h][j]=now,now=j;
  }
  start.current[h]=now;
  if(now!=m)start.offered.mark(now);
 }
 for(int u=0;u<=m;u++)for(int v=0;v<=m;v++){
  int a=job[u].last,b=job[v].from;
  known[u][v]=rev?net.rate[b][a]:net.rate[a][b];
 }
 if(slots)for(int k=0;k<r-l;k++)for(int j=0;j<m;j++)
  placement[k][j]=net.likely[rev?r-1-k:l+k][job[j].from];
}
void advance(Heads&to,const Heads&from,Mask rem,int chosen,int m){
 to.offered={};
 for(int h=0;h<views;h++){
  int k=from.current[h];
  if(k==chosen)while(k!=m&&!rem.has(k))k=successor[h][k];
  to.current[h]=k;
  if(k!=m)to.offered.mark(k);
 }
}
