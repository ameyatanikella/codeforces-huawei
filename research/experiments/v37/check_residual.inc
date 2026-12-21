int main(){
 T_START=chrono::steady_clock::now();
 long long matched=0,nodes=0,runs=0,neg=0,witnesses=0,refused=0;
 for(int b=0;b<330;b++){
  int n=b<30?9:2+randomBits.range(7);
  vector<double>w(n*n);vector<int>q(n);iota(q.begin(),q.end(),0);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   w[i*n+j]=randomBits.range(b%3?300:4)-13;
   if(i!=j&&b%2&&randomBits.range(5)==0)w[i*n+j]=-100000000;
  }
  auto p=assignment(w,n,-1);
  double score=atlas.compute(w,n,p);
  vector<double>fixed(n*n,-1.e20),omit(n,-1.e20);double best=-1.e20;
  do{
   double x=0;for(int i=0;i<n;i++)x+=w[i*n+q[i]];
   best=max(best,x);runs++;
   for(int i=0;i<n;i++){
    int e=i*n+q[i];fixed[e]=max(fixed[e],x);
    if(q[i]!=atlas.match[i])omit[i]=max(omit[i],x);
   }
  }while(next_permutation(q.begin(),q.end()));
  assert(score==best);
  for(int i=0;i<n;i++){
   assert(fabs(atlas.fit[i]*atlas.scalef-score+omit[i])<=1.e-6);
   assert(atlas.fee[atlas.match[i]]==atlas.fit[i]);
   for(int j=0;j<n;j++){
    double v=score-fixed[i*n+j];
    assert(v>=0&&fabs(atlas.regret[i][j]*atlas.scalef-v)<max(1.e-5,2.e-7*v));
    assert(w[i*n+atlas.match[i]]-w[i*n+j]+atlas.distance[atlas.row[j]][i]==v);
    matched++;neg+=atlas.distance[atlas.row[j]][i]<0;
    // Individual appeal can conflict with the global cost of requiring this edge.
    for(int k=0;k<n;k++)if(w[i*n+k]>w[i*n+j]&&fixed[i*n+k]<fixed[i*n+j])witnesses++;
   }
   nodes++;
  }
 }
 for(int b=0;b<20;b++){
  State a=generateCase(b==0?500:51+randomBits.range(64),b,false);
  for(int i=0;i<N;i++){
   assert(atlas.match[atlas.row[i]]==i);
   for(int j=0;j<N;j++)assert(atlas.distance[i][j]+atlas.distance[j][i]>=0);
   for(int j:preferred[i])assert(canBeAdj(i,j));
  }
 }
 printf("Verified %lld forced edges, %lld exclusions, %lld matchings, %lld negative distances and %lld conflicting rankings.\n",matched,nodes,runs,neg,witnesses);
}
