int main(){
 T_START=chrono::steady_clock::now();CPU_START=clock();
 auto&g=guidePath;
 int paths=0,vertices=0,native=0,novel=0,checked=0;
 for(int run=0;run<610;run++){
  int n=run?3+randomBits.range(7):4;
  auto s=generateCase(n,run,false);
  WindowPenalty w;
  for(int i=0;i<n;i++)w.multiplier[i]=1+randomBits.range(14);
  int rows=1+randomBits.range(31);
  g.rows=1+randomBits.range(rows+1);g.blendAge=randomBits.uni();
  net.n=rows;
  for(int i=0;i<net.n;i++){
   vector<int> path=s.p;
   for(int j=0;j<n*n;j++){
    int k=randomBits.range(n-1),v=path[k],u=path[k+1];
    if(find(pred[u].begin(),pred[u].end(),v)==pred[u].end())swap(path[k],path[k+1]);
   }
   copy_n(path.begin(),n,net.p[i]);
  }
  double price=randomBits.uni()*2.1,pressure=randomBits.uni()*.0001;
  if(!run){
   fill(SR.begin(),SR.end(),0);
   SR[1]=SR[11]=99000;SR[6]=75000;SR[7]=96000;SR[4]=SR[2]=SR[14]=10000;
   fill_n(O.begin(),4,100);fill_n(PIN.begin(),4,1);initQ(12);
   s.init(vector<int>{0,1,3,2});net.n=1;g.rows=2;
   int second[]={1,0,2,3};copy_n(second,4,net.p[0]);
  }
  g.solve(s,w,price,pressure);
  int take=min(g.rows,net.n+1);
  int options[1024]={};bool old[10][10]={};
  int span=max(take-1,int(net.n*g.blendAge));
  for(int i=0;i<take;i++){
   int ix=i?net.n-1-int(double(i-1)*span/(take-1)):0;
   int mask=0,last=-1;
   for(int t=0;t<n;t++){
    int v=i?net.p[ix][t]:s.p[t];options[mask]|=1<<v;mask|=1<<v;
    if(last!=-1)old[last][v]=true;
    last=v;
   }
  }
  double ref[10][10]={},peak=-1e90;for(auto&v:ref)fill_n(v,10,-1e90);
  int a[10]={};
  function<void(int,int)> walk=[&](int set,int k){
   vertices++;
   if(k==n){
    ++paths;
    double val=0;
    for(int j=0;j<n;j++){
     int u=a[j];
     if(j)val+=sv(a[j-1],u)*s.invQG-.002*rv(a[j-1],u);
     for(int i=0;i<j;i++)val-=price*O[a[i]]*PIN[u]/B;
     val-=pressure*w.multiplier[u]*max({0,lo[u]-j,j-hi[u]});
    }
    peak=max(peak,val);
    for(int i=1;i<n;i++)ref[a[i-1]][a[i]]=max(ref[a[i-1]][a[i]],val);
    return;
   }
   for(int v=0;v<n;v++)if((options[set]>>v)&1){
    assert(!(set>>v&1));a[k]=v;walk(set|(1<<v),k+1);
   }
  };
  walk(0,0);assert(abs(peak-g.top)<1.e-9);
  for(int i=0;i<n;i++)for(int j=0;j<n;j++){
   checked++;assert(abs(ref[i][j]-g.edge[i][j])<1e-9);
   if(g.edge[i][j]>-1e20){if(old[i][j])native++;else novel++;}
  }
  if(!run){
   assert(!old[1][2]&&abs(g.edge[1][2]-g.top)<1.e-10&&g.edge[1][3]<g.top);
   printf("Unseen 2 to 3 has a better completion than 2 to 4 by %.10f\n",g.top-g.edge[1][3]);
  }
 }
 assert(novel>0);
 for(int it=0;it<28;it++){
  auto s=generateCase(200+randomBits.range(301),it,false);
  WindowPenalty w;fill_n(w.multiplier,N,4);w.init(s);
  g.rows=96;net.n=100+randomBits.range(3730);
  for(int t=0;t<net.n;t++){
   copy_n(s.p.begin(),N,net.p[t]);
   for(int j=0;j<20;j++){
    int k=randomBits.range(N-1),x=net.p[t][k],y=net.p[t][k+1];
    if(find(pred[y].begin(),pred[y].end(),x)==pred[y].end())swap(net.p[t][k],net.p[t][k+1]);
   }
  }
  g.now=0;g.priceLinks(s,w,1.,.0001,.8,.00014);
  assert(isfinite(g.top));
  for(int i=0;i<N;i++)for(int v:preferred[i])assert(pathRank[i][v]>=0&&pathRank[i][v]<=g.weight);
 }
 printf("Verified %d paths through %d partial orders, %d edge values, %d observed and %d unobserved, plus 28 large trials.\n",paths,vertices,checked,native,novel);
}
