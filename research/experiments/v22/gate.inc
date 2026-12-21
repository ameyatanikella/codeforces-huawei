static int boundL[505],boundH[505],pushL[505],pushH[505];
static double damp,localcost,lockstep,shove,recoil,diverse;
static void corridor(const State&s){
 pushL[0]=pushH[0]=0;
 for(int i=0;i<N;i++){
  int u=s.p[i],l=lo[u],h=hi[u];
  for(int w:pred[u])l=max(l,s.pos[w]+1);
  for(int w:succ[u])h=min(h,s.pos[w]-1);
  boundL[u]=l;boundH[u]=h;
  pushL[i+1]=pushL[i]+(i<=lo[u]);
  pushH[i+1]=pushH[i]+(i>=hi[u]);
 }
}
