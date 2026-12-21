struct ListStat{
 int target[505];
 uint8_t chosen[505][505];
 double c[505][505],a[505][505],raw;
 int overlap,needed,recall,redundant,ins,outs;
 void tally(const State&s){
  for(int u=0;u<N;u++)fill_n(chosen[u],N,0);
  for(int u=0;u<N;u++)for(int k=0;k<min(5,PREFN[u]);k++)chosen[u][PREF[24*u+k]&65535]|=1;
  for(int v=0;v<N;v++)for(int k=0;k<min(5,nr[v]);k++)chosen[invQ[v][k]][v]|=2;
  raw=0;overlap=needed=recall=redundant=ins=outs=0;
  for(int u=0;u<N;u++){
   int y=target[u];
   if(y!=N&&s.pos[u]+1!=s.pos[y]){
    needed++;
    recall+=!!chosen[u][y];redundant+=chosen[u][y]==3;
    outs+=!!(chosen[u][y]&1);ins+=!!(chosen[u][y]&2);
   }
   for(int v=0;v<N;v++)if(chosen[u][v]){
    if(chosen[u][v]&1)raw+=a[u][v];
    if(chosen[u][v]&2)raw+=c[u][v];
    overlap+=chosen[u][v]==3;
   }
  }
 }
 void begin(const State&s,double z[][12]){
  for(int v=0;v<N;v++)for(int j=0;j<nr[v];j++)c[invQ[v][j]][v]=z[v][j];
  for(int u=0;u<N;u++)for(int j=0;j<PREFN[u];j++){
   int v=PREF[u*24+j]&65535;
   a[u][v]=merit0[u][v];
  }
  tally(s);
 }
 void record(const State&s,double price){
  double old=raw-price*overlap;
  printf("%d %d %d %d %d %d %d",N,overlap,needed,recall,redundant,outs,ins);
  tally(s);double d=raw-price*overlap-old;
  if(d<-.001)abort();
  printf(" %d %d %d %d %d %.9f\n",overlap,recall,redundant,outs,ins,d);
 }
}listStat;
