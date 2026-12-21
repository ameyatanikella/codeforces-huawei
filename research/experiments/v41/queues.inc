  if(count<2||count>K||width<2||length<1)return false;
  int l=clamp(x-r.range(width),0,max(0,N-width)),h=min(N,l+width);
  // Rank runs by the cost of closing the gap behind them. Estimate
  // the value of the two exposed ends using the assignment prices.
  struct Run{double val;int first,last;};
  Run runs[505];
  double slope=.001*s.invQG;
  auto value=[&](int u,int v){
   unsigned q=junction[u][v];
   return slope*(q&524287)-.000002*(q>>19);
  };
  for(int i=l;i<h;++i){
   int p=i?s.p[i-1]:N,u=s.p[i];
   Run opt={-1.e9,i,i};
   for(int j=i+1;j<=min(i+length,h);++j){
    int q=j<N?s.p[j]:N,t=s.p[j-1];
    double gap=value(p,q)-value(p,u)-value(t,q);
    double val=gap+credit*(bid[u]+res[t])+scal*(fuzz*shock[r.next()&65535]-.025*(j-i));
    if(val>opt.val)opt={val,i,j};
   }
   runs[i-l]=opt;
  }
  auto cmp=[](const Run&u,const Run&v){return u.val>v.val;};
  int n=min(h-l,count*3);
  partial_sort(runs,runs+n,runs+h-l,cmp);
  int k=0;
  for(int t=0;t<n&&k<count;t++){
   auto q=runs[t];
   int j=1;
   while(j<=k&&b[j]<=q.first)++j;
   if(j<=k&&a[j]<q.last)continue;
   for(int z=k;z>=j;--z)a[z+1]=a[z],b[z+1]=b[z];
   a[j]=q.first;b[j]=q.last;++k;
  }
  return k>=2&&solve(s,w,r,l,h,k,invT,price,pressure,stop);
 }
};
