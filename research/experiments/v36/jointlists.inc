// Coordinate maximization over the end(s) that can propose each link.
struct Assignment{
 int rounds=atoi(envs("SWEEPS","2"));
 double price=atof(envs("DUPE",".85")),ratio=atof(envs("SHARED","1"));
 int mark[505][505],id=0;
 long long moved=0,same=0,exposed=0;
 double time=0;
 void update(const State&s,int sh,double col[][12]){
  if(!rounds)return;
  double t=elapsed();
  short src[505][12];float base[505][12];
  for(int v=0;v<N;v++)for(int k=0;k<nr[v];k++){
   int u=src[v][k]=invQ[v][k];base[v][k]=advice0[u][v];
  }
  for(int it=0;it<rounds;it++){
   ++id;
   for(int u=0;u<N;u++)for(int i=0;i<min(5,PREFN[u]);i++)mark[u][PREF[u*24+i]&65535]=id;
   int swaps=0;
   for(int v=0;v<N;v++){
    double high[12];int ids[12];int used=0;
    for(int k=0;k<nr[v];k++){
     int u=src[v][k];
     double r=col[v][k]-price*(mark[u][v]==id);
     int i=used++;
     while(i&&r>high[i-1])high[i]=high[i-1],ids[i]=ids[i-1],--i;
     high[i]=r;ids[i]=k;
    }
    for(int i=0;i<used;i++){
     int k=ids[i],u=src[v][k];
     advice0[u][v]=base[v][k]-float((i<5)?ratio*price/.52:0.);
     swaps+=i<5&&u!=invQ[v][i];invQ[v][i]=u;
    }
   }
   moved+=swaps;
   if(!swaps&&it)break;
   for(int u=0;u<N;u++){rerank(s,u);fillQ(u,sh);}
  }
  ++id;
  for(int u=0;u<N;u++)for(int j=0;j<min(5,PREFN[u]);j++){mark[u][PREF[u*24+j]&65535]=id;exposed++;}
  for(int v=0;v<N;v++)for(int j=0;j<min(5,nr[v]);j++)same+=mark[invQ[v][j]][v]==id;
  time+=elapsed()-t;
 }
} assign0;
