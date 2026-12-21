 int extra=atoi(envs("ADD","900")),method=atoi(envs("HOW","0")),radius=atoi(envs("LAG","256")),slip=atoi(envs("OFFSET","10")),style=atoi(envs("REF","0"));
 void grow(const State&s,RNG&rand){
  int old=n;
  int rank[3][505],order[1012],prev[505];
  if(!old)return;
  for(int trial=0;trial<extra&&n<M-1;trial++){
   int q=rand.range(old),lag=1+rand.range(radius);
   int j=q-lag>=0?q-lag:q+lag<old?q+lag:rand.range(old);
   int c=rand.range(old);
   int op=method<0?rand.range(5):method;
   auto perm=[&](int h,int k)->int{
    if(h==0)return style==1?s.p[k]:p[q][k];
    if(h==1)return style==2&&n>old?p[old+rand.range(1)][k]:p[j][k];
    return style==3?s.p[k]:p[c][k];
   };
   for(int i=0;i<N;i++)for(int t=0;t<2+(op==2);t++)rank[t][perm(t,i)]=i;
   if(op>=4){
    int i=0,j=0,l=N;bool seen[505]={};
    for(int k=0;k<N;k++){
     while(seen[perm(0,i)])++i;
     while(seen[perm(1,j)])++j;
     int x=perm(0,i),y=perm(1,j);
     auto judge=[&](int v){
      uint32_t link=junction[l][v];
      double z=(link&524287)*s.invQG*.001-(link>>19)*.000002-bid[v];
      int off=max({0,lo[v]-k,k-hi[v]});
      return z-.0018*off+(op==4?0.:.00035*(rand.uni()-.5));
     };
     if(x!=y){
      if(hi[x]>k&&hi[y]<=k)x=y;
      else if(hi[y]>k&&hi[x]<=k){}
      else if(op==6?(rand.next()&1):judge(y)>judge(x))x=y;
     }
     p[n][k]=l=x;seen[x]=true;
    }
    ++n;continue;
   }
   int delta=rand.range(slip+1);
   double w=.07+.86*rand.uni();
   int last=0;fill_n(order,2*N+2,-1);
   for(int k=0;k<N;k++){
    int u=perm(0,k),a=rank[0][u],b=rank[1][u],t;
    if(op==0)t=max(a,b-delta);
    else if(op==1)t=min(a,b+delta);
    else if(op==2){
     int z=rank[2][u];t=max(min(a,b),min(max(a,b),z));
    }else t=clamp((int)(2.*(w*a+(1.-w)*b)),0,2*N);
    prev[u]=order[t];order[t]=u;last=max(t,last);
   }
   int k=0;
   for(int i=0;i<=last;i++)for(int u=order[i];u>=0;u=prev[u])p[n][k++]=u;
   ++n;
  }
 }
