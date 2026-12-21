// Reorder precisely the union of intervals of impossible cuts.
static bool repairBox(int16_t *p,int l,int h,int side){
 int n=h-l;
 if(n>64)return false;
 int due[64]={},where[64],pick[64];
 bool used[64]={};
 for(int i=0;i<n;++i){
  int job=p[l+i],v=side?h-1-lo[job]:hi[job]-l;
  if(v<0)return false;
  where[i]=min(n-1,v);++due[where[i]];
 }
 for(int t=0;t<n;t++){
  int k=side?h-1-t:l+t;
  int pending=0,cap=t;
  for(;cap<n;cap++){
   pending+=due[cap];
   if(pending>=cap-t+1)break;
  }
  int i=0;
  for(;i<n;i++){
   int j=side?n-i-1:i,v=p[l+j];
   if(!used[j]&&where[j]<=cap&&lo[v]<=k&&hi[v]>=k){
    --due[where[j]];used[j]=true;
    pick[k-l]=v;break;
   }
  }
  if(i==n)return false;
 }
 copy_n(pick,n,p+l);
 return true;
}
static void bridgeTimes(int16_t *p,int n,int side){
 int end[505]={};bool missing=false;
 for(int k=0;k<n;k++){
  int v=p[k],t=clamp(k,lo[v],hi[v]);
  if(k>t)end[t]=max(end[t],k);
  if(k<t)end[k]=max(end[k],t);
 }
 for(int l=0;l<n;l++){
  if(end[l]<=l)continue;
  int h=end[l];
  for(int u=l+1;u<=h;u++)h=max(h,end[u]);
  missing|=!repairBox(p,l,h+1,side);l=h;
 }
 if(missing)projectTimes(p,n,1);
}
