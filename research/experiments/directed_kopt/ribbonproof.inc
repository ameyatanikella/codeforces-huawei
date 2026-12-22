   if(N<=10){
    int A[11]={},B0[11]={};
    for(int i=0;i<N;i++){
     A[i+1]=A[i]|(1<<s.p[i]);B0[i+1]=B0[i]|(1<<other[i]);
    }
    double best=-1e30;
    auto dfs=[&](auto&&self,int k,int seen,int prev,ll ctx,double cost)->void{
     if(k==N){best=max(best,cost);return;}
     int l=A[k+1],r=B0[k+1];
     for(int x=0;x<N;x++)if(!(seen>>x&1)&&w.distance(x,k)==0){
      int after=seen|1<<x;
      if((after&~(l|r))||(l&r&~after))continue;
      if(min(__builtin_popcount(after&~l),__builtin_popcount(after&~r))>1)continue;
      bool allowed=true;
      for(int a:pred[x])if(!(seen>>a&1))allowed=false;
      if(allowed)self(self,k+1,after,x,ctx+O[x],cost+edge(prev,x)-bill*double(ctx*PIN[x]));
     }
    };
    dfs(dfs,0,0,N,0,0);
    if(abs(best-target)>1e-8)abort();
   }
