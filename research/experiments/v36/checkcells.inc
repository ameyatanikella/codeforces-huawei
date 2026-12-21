int main(){
 T_START=chrono::steady_clock::now();
 matching.scale=.089;matching.bias=.6;matching.rule=1;
 long long tried=0,pairs=0,ranked=0;
 for(int z=0;z<85;++z){
  int n=z<80?2+randomBits.range(55):(z==80?500:160+randomBits.range(280));
  generateCase(n,z,false);matching.calc(1./QG_EST);
  for(int groups:{1,4,8,16}){
   cells.start(groups,(z%3)?.16:0.);
   ++tried;int k=0;
   for(auto point:cells.y){
    ++pairs;
    int i=point.a,j=point.b;double sum=0.;
    if(i==N||j==N){
     assert(k+1==point.last);
     auto v=cells.x[k++];
     assert(v.a==i*16+(j==N?(n-1)/cells.size:0)&&v.b==j*16&&abs(v.p-point.den)<point.den*1.e-6+1.e-30);
     continue;
    }
    int a=max(lo[i],lo[j]-1),b=min(hi[i],hi[j]-1);
    assert(a<=b&&point.last>k);
    for(int rank=a;rank<=b;){
     ++ranked;auto v=cells.x[k++];
     int ix=rank/cells.size,jx=(rank+1)/cells.size;
     assert(v.a==i*16+ix&&v.b==j*16+jx);
     int start=rank;
     while(rank<=b&&rank/cells.size==ix&&(rank+1)/cells.size==jx)rank++;
     assert(abs(v.p/point.den-double(rank-start)/(b-a+1))<1.e-5);
     sum+=v.p;
    }
    assert(k==point.last&&abs(sum-point.den)<1.e-5*point.den);
   }
   assert(k==int(cells.x.size()));
   for(int it=0;it<12;it++)cells.pass(false,z%2?.25:0);
   cells.pass(true,0.);
   assert(isfinite(cells.residual)&&isfinite(cells.capacity));
   for(auto b:cells.y)assert(isfinite(cells.amount[b.a][b.b]));
   for(int i=0;i<=N;i++){
    int j=(i+1)%(N+1);
    assert(matching.mass[i][j]>0&&cells.amount[i][j]>-16.2);
   }
  }
 }
 printf("Checked %lld profiles, %lld pairs, %lld rank groups.\n",tried,pairs,ranked);
}
