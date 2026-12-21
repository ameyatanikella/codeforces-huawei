// Sensitivity of a global assignment, in integer score units.
// Match dummy N as well. Compare every forced edge with the optimum
// after reassigning the affected heads by a shortest alternating path.
struct AssignmentMap{
 static constexpr double scalef=1.e7;
 int distance[504][504],row[504],match[504];
 float regret[504][504];
 double power=atof(envs("ARCGAIN","1.05")),cost=atof(envs("ARCOST",".21")),tilt=atof(envs("ARTILT",".54"));
 double learn=atof(envs("ARLEARN",".7")),direct=atof(envs("ARDIFF",".48")),front=atof(envs("ARBAND","0"));
 int weightMode=atoi(envs("ARSTYLE","0"));
 double fit[505],fee[505];
 double compute(const vector<double>&w,int n,const vector<int>&p){
  double total=0.;
  for(int j=0;j<n;j++){
   row[j]=p[j+1]-1;match[row[j]]=j;total+=w[row[j]*n+j];
  }
  for(int i=0;i<n;i++){
   double z=w[i*n+match[i]];
   for(int j=0;j<n;j++)distance[i][j]=int(z-w[i*n+match[j]]);
  }
  // All weights are integral. There are no negative cycles. Any
  // source can reach a target directly, bounding each shortest distance.
  for(int k=0;k<n;k++)for(int i=0;i<n;i++)if(i!=k){
   int x=distance[i][k];int*dst=distance[i];const int*via=distance[k];
   for(int j=0;j<n;j++)dst[j]=min(dst[j],x+via[j]);
  }
  for(int i=0;i<n;i++){
   fit[i]=1.e20;
   for(int j=0;j<n;j++){
    double x=w[i*n+match[i]]-w[i*n+j]+distance[row[j]][i];
    regret[i][j]=float(x/scalef);
    if(j!=match[i])fit[i]=min(fit[i],x/scalef);
   }
   fee[match[i]]=fit[i];
  }
  return total;
 }
 void prepare(double qq){
  int n=N+1;vector<double>w(n*n,-1.e8);
  double unit=.001+38*min(.01,qq);
  for(int i=0;i<N;i++){
   if(hi[i]==N-1)w[i*n+N]=0;
   if(!lo[i])w[N*n+i]=0;
   for(int j=0;j<N;j++)if(weight[i][j]>-1.e5){
    double f=sv(i,j)*qq-.002*rv(i,j)-cost*tax[i][j];
    w[i*n+j]=round(clamp(f,-.1,.1)*scalef);
   }
  }
  auto p=assignment(w,n,-1);compute(w,n,p);
  for(int i=0;i<N;i++)for(int j=0;j<N;j++){
   double x=regret[i][j];
   if(weightMode==1)x-=.5*(fit[i]+fee[j]);
   if(weightMode==2)x+=.5*(fit[i]+fee[j]);
   if(weightMode==3)x+=match[i]==j?-fit[i]:0.;
   regret[i][j]=float(clamp(x,-unit,unit));
  }
 }
 double ranked(int i,int j,bool in){
  double w=weight[i][j]-alpha*(in?res[i]:bid[j]);
  return w-power*(regret[i][j]+tilt*(w-(in?bid[j]:res[i])));
 }
} atlas;
