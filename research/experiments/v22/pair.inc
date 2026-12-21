static int opp[505][4],pairsN[505],take,blend,presort;
static void paired(const State&s,int u){
 int i=s.pos[u]+1,x=s.at(i);
 int h=0;
 double score[4];
 if(x>=0)for(int v:preferred[u]){
  int j=s.pos[v],y=s.at(j-1);
  if(j==i||y<0||x==y||abs(j-i)<2)continue;
  double penalty=0;
  if(presort){
   int z=max({0,lo[v]-i,i-hi[v],lo[x]-j,j-hi[x]});
   int w=max({0,lo[y]+1-i,i-1-hi[y],lo[u]+1-j,j-1-hi[u]});
   penalty=(.001+38*s.invQG)*(.52*abs(i-j)/N+.07*min(12,min(w,z)));
  }
  double q=(sv(u,v)+sv(y,x)-sv(y,v))*s.invQG-.002*(rv(u,v)+rv(y,x)-rv(y,v))-penalty;
  if(h==take&&score[h-1]>=q)continue;
  int k=min(h,take-1);
  while(k&&score[k-1]<q)score[k]=score[k-1],opp[u][k]=opp[u][k-1],--k;
  score[k]=q;opp[u][k]=v;
  if(h<take)++h;
 }
 pairsN[u]=h;
}
