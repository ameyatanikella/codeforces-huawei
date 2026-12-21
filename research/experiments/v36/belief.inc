// Infer prices once per case. Use the same iteration-0 proposal adjustment
// on both static and dynamic short lists. No price enters solution scoring.
struct Guide{
 double P[505],Q[505],bonus[505][505];
 int mode=atoi(envs("PLACE","7")),bins=atoi(envs("CELLS","16")),times=atoi(envs("ROUNDS","12"));
 double amount=atof(envs("LAYER",".75")),base=atof(envs("COMMONQ",".68")),price=atof(envs("ROW",".86")),
   fee=atof(envs("FEE",".16")),cap=atof(envs("LOAD",".25")),value=atof(envs("FRACTION",".44"));
 void init(){
  if(!mode||N<100){mode=0;return;}
  matching.scale=.089;matching.bias=.6;matching.rule=1;
  matching.calc(1./QG_EST);
  if(bins){
   cells.start(bins,fee);
   for(int k=0;k<=times;k++)cells.pass(k==times,cap);
  }
  for(int u=0;u<N;u++){
   P[u]=price*alpha*(matching.u[u]-res[u]);
   Q[u]=price*alpha*(matching.v[u]-bid[u]);
   for(int v=0;v<N;v++)if(weight[u][v]>-1e5)
    bonus[u][v]=matching.temperature*(base*matching.affinity(u,v)+amount*cells.amount[u][v]);
  }
 }
} guide;
