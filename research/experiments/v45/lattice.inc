 // The minimum and maximum of two topological ranks are topological
 // ranks with ties. Their level sets are respectively unions and
 // intersections of observed prefixes. At most two jobs share a bin.
 void extend(int lag,int copies,int style){
  int old=n;
  int a[505],h[505],g[505];
  for(int j=old-1;j>=lag&&n+copies<M;j-=2){
   for(int i=0;i<N;i++)a[p[j][i]]=i;
   for(int r=0;r<copies;r++){
    int d=(r+(j>>1))&1;
    fill_n(h,N,-1);
    for(int i=0;i<N;i++){
     int v=p[j-lag][i],k=d?max(i,a[v]):min(i,a[v]);
     int x=h[k];
     if(x<0)h[k]=v,g[k]=-1;
     else if(style==1||(style==2&&sv(x,v)<sv(v,x)))g[k]=x,h[k]=v;
     else g[k]=v;
    }
    int q=0;
    for(int i=0;i<N;i++)if(h[i]>=0){
     p[n][q++]=h[i];if(g[i]>=0)p[n][q++]=g[i];
    }
    ++n;
   }
  }
 }
