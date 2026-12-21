#include "common.inc"
#include "assign.inc"
int main(){
 readAll();preprocess();model.setup();
 for(int rep=0;rep<10&&sec()<1.25;rep++){
  Plan h;model.solve(h);
  V p=decode(h,.008,.9,0,0);offer(p);
  int have=0,cycles=0,done[M]={};
  for(int k=0;k<=n;k++)if(!done[k]){
   for(int u=k;!done[u];u=h.next[u])done[u]=1;
   cycles++;
  }
  if(!p.empty())for(int i=1;i<n;i++)have+=h.next[p[i-1]]==p[i];
  fprintf(stderr,"assignment %d %d %.5f %.5f\n",cycles,have,points(objective(p)),sec());
 }
 if(!winner.empty())finish();
}
