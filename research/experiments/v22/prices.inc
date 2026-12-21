// Approximate loss if each outgoing or incoming link has to take its next-best alternative.
static double res[505],bid[505],weight[505][505],alpha,beta,gammaX;
static int depth;
static void edgePrices(double t){
 alpha=atof(envs("ALPHA",".72"));beta=atof(envs("BETA",".55"));gammaX=atof(envs("GAMMA",".48"));
 depth=atoi(envs("DEPTH","4"));
 for(int u=0;u<N;++u)for(int v=0;v<N;++v)
  weight[u][v]=canBeAdj(u,v)?sv(u,v)*t-.002*rv(u,v):-1e9;
 for(int pass=0;pass<depth;++pass){
  for(int i=0;i<N;++i){
   double best=-1e6,second=best;
   for(int j=0;j<N;++j){
    double q=pass%2?weight[j][i]-res[j]:weight[i][j]-bid[j];
    if(q>best)second=best,best=q;
    else if(q>second)second=q;
   }
   if(second<-10)second=best<-10?0:best;
   double &x=pass%2?bid[i]:res[i];
   x=.55*x+.45*(beta*second+(1-beta)*best);
  }
 }
}
