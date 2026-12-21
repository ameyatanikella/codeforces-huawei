def model():
    add('static void edgePrices(double t){',inc('entropy'))
def entropic():
    model()
    add('static void makeCandidates(){','''static void balanceGraph(double slope,int pass){
 if(N<50)return;
 int use=atoi(envs("APPLY","3"));
 if(!(use&pass))return;
 double amount=atof(envs("INFER",".86")),q=atof(envs("GEOMETRY",".68"));
 matching.calc(slope);
 for(int i=0;i<N;i++){
  res[i]+=amount*(matching.u[i]-res[i]);
  bid[i]+=amount*(matching.v[i]-bid[i]);
  if(q!=0)for(int j=0;j<N;j++)if(weight[i][j]>-1e5)
   weight[i][j]+=q*matching.temperature*matching.affinity(i,j);
 }
}''')
    rep('edgePrices(1.0/max(1.0,Qsum+s.G));', '''{
  double slope=1./max(1.,Qsum+s.G);
  edgePrices(slope);balanceGraph(slope,2);
 }''')
    add(' makeCandidates();\n vector<pair<string,vector<int>>>seeds;', ' balanceGraph(1./QG_EST,1);')
