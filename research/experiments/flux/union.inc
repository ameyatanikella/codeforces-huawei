struct Join{
 int x[M],y[M],z[M],next[M],group[M],cycles,flip[M];
 int tries=0,works=0;
 V out;
 void combine(const V&a,const V&b,int cap,bool bypos=false){
  int limit=bypos?n:n+1;
  for(int i=0;i<n;i++){
   x[bypos?i:(i?a[i-1]:n)]=a[i];
   y[bypos?i:(i?b[i-1]:n)]=b[i];
  }
  if(!bypos)x[a.back()]=y[b.back()]=n;
  for(int i=0;i<limit;i++)next[x[i]]=i,group[i]=-1;
  cycles=0;
  for(int i=0;i<limit;i++)if(x[i]!=y[i]&&group[i]<0){
   int j=i;
   do{group[j]=cycles;j=next[y[j]];}while(j!=i);
   cycles++;
  }
  if(cycles<2)return;
  out.resize(n);
  int count=1<<min(cap,cycles);
  for(int mask=1;mask<count-1;mask++){
   tries++;
   for(int i=0;i<cycles;i++)flip[i]=cycles>cap?dice(2):(mask>>i&1);
   for(int k=0;k<limit;k++)z[k]=group[k]>=0&&flip[group[k]]?y[k]:x[k];
   if(bypos)copy_n(z,n,out.begin());
   else{
    int v=z[n],k=0;
    while(k<n&&v!=n){out[k++]=v;v=z[v];}
    if(k<n||v!=n)continue;
   }
   double val=objective(out);
   if(val>-1e10)works++;
   if(val>record+1e-13)record=val,winner=out;
  }
 }
};
