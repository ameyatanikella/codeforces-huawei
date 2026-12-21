  // Odd and even runs each form a queue in original route order.
  // For each pair of queue prefixes, record the winning predecessor
  // for each possible last source and length of the fixed subsequence.
  for(int y=0;y<=k/2;++y)for(int x=0;x<=(k+1)/2;++x){
   int m=y*W+x,tail[3]={0,x?2*x-1:0,2*y};
   if(!(x&3)&&elapsed()>=stop)return false;
   int first=0,last=n;
   unsigned mask=0;
   span[m]=0;tokens[m]=0;
   for(int j=1;j<=k;j++){
    if(j<=tail[(j&1)?1:2]){
     mask|=1u<<(j-1);
     first=max(first,low[j]);span[m]+=b[j]-a[j];tokens[m]+=s.PO[b[j]]-s.PO[a[j]];
    }else last=min(last,high[j]);
   }
   for(int i=0;i<=n;i++){
    auto t=dp[m][i];
    for(int j=0;j<3;j++)t[j].f=bad;
    if(i<first||i>last)continue;
    if(!m&&!i){t[0]={0,-1};continue;}
    for(int d=0;d<3;d++){
     int cell=m,f=i,u,cost=0;
     ll bill;
     if(d){
      int j=tail[d];
      if(!j||(pre[j]&~mask)||i>high[j])continue;
      cell-=d==1?1:W;u=s.p[a[j]];bill=charge[j];
      for(int x=a[j];x<b[j];x++){
       int v=s.p[x],z=w.distance(v,l+i+span[cell]+x-a[j]);
       if(z>8){cost=-1;break;}
       cost+=w.multiplier[v]*z;
      }
      if(cost<0)continue;
     }else{
      if(!i)continue;
      u=fixed[i];--f;bill=PIN[u];
      int z=w.distance(u,l+f+span[m]);
      if(z>8)continue;
      cost=w.multiplier[u]*z;
     }
     // Removing the last piece fixes the preceding cell. That cell
     // determines the position, emitted tokens and available last jobs.
     auto p=dp[cell][f];
     double best=bad;int prev=-1;
     for(int q=0;q<3;q++)if(p[q].f>bad){
      // If both pieces use the same queue, its previous tail is two
      // run indices earlier. An empty queue has no finite label here.
      int v=q?s.p[b[tail[q]-2*(d==q)]-1]:fixed[f];
      double val=p[q].f+edge(v,u);
      if(val>best)best=val,prev=q;
     }
     if(prev>=0)t[d]={best-(tokens[cell]+po[f])*bill*unit-cost*pressure,prev};
    }
   }
  }
  int m=k/2*W+(k+1)/2,tail[3]={0,k-(k%2==0),k-k%2};
  double best=bad;int at=-1;
  for(int j=0;j<3;j++){
   auto &q=dp[m][n][j];if(q.f==bad)continue;
   double f=q.f+edge(j?s.p[b[tail[j]]-1]:fixed[n],after);
   if(f>best)best=f,at=j;
  }
  if(at<0)return false;
  auto p=s.p;
  int pos=h;
  while(m||n){
   int q=dp[m][n][at].prev;
   if(!at)p[--pos]=fixed[n--];
   else{
    int j=tail[at];tail[at]-=2;
    for(int x=b[j];x>a[j];)p[--pos]=s.p[--x];
    m-=at==1?1:W;
   }
   at=q;
  }
