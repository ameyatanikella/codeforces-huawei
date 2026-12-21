// Parse nested block reversals. Every node records the interval of legal
// starts of its ENTIRE expansion and its two exposed endpoints.
struct Label{
 double f;
 short x,y,L,H,h,i,j;
};
struct List{
 Label a[5];int n;
 void offer(Label x,int cap){
  if(x.L>x.H||x.H<0)return;
  if(n==cap&&x.f<=a[n-1].f+1e-12)return;
  int q=n;
  for(int p=0;p<n;p++)if(a[p].x==x.x&&a[p].y==x.y){
   if(x.f<=a[p].f+1e-12)return;
   q=p;break;
  }
  if(q==n){if(n==cap)--q;else n++;}
  while(q&&a[q-1].f<x.f)a[q]=a[q-1],--q;
  a[q]=x;
 }
};
static int chart(State&s,RNG&rng,int width,int cap,int skip,double stop,double mu){
 static List S[505][65];
 static short minp[505][505];
 int m=0,q[505],slot[505];double ori[505]={},dp[505]={};
 int rgt[505]={};Label picked[505];
 auto e=[&](int u,int v){return sv(u,v)*s.invQG-.002*rv(u,v);};
 for(int i=0;i<N;i++){
  if(!i||skip==1||!rng.range(skip))q[m++]=i;
  slot[s.p[i]]=m-1;
  ori[i+1]=ori[i]+e(s.at(i-1),s.p[i]);
 }
 q[m]=N;
 // minp[h][b] is the last atom before h with an edge into [h,b).
 for(int h=0;h<m;h++){
  int low=-1;
  for(int b=h+1;b<=min(m,h+width);b++){
   for(int i=q[b-1];i<q[b];i++)for(int u:pred[s.p[i]])if(slot[u]<h)low=max(low,slot[u]);
   minp[h][b]=low;
  }
 }
 for(int l=m-1;l>=0;l--){
  if((l&7)==0&&elapsed()>stop)return -1;
  int L=q[l];dp[l]=dp[l+1];
  int low=0,high=N;
  for(int r=l+1;r<=min(m,l+width);r++){
   int R=q[r],size=R-L;
   for(int b=q[r-1];b<R;b++)low=max(low,lo[s.p[b]]-b+L),high=min(high,hi[s.p[b]]-b+L);
   auto&t=S[l][r-l];t.n=0;
   double orig=ori[R]-ori[L+1];
   t.offer({orig,(short)s.p[L],(short)s.p[R-1],(short)low,(short)high,0,0,0},cap);
   for(int h=l+1;h<r;h++){
    auto&A=S[l][h-l];auto&C=S[h][r-h];
    int k=q[h];double fee=((s.PO[R]-s.PO[k])*(s.PP[k]-s.PP[L])-(s.PP[R]-s.PP[k])*(s.PO[k]-s.PO[L]))*INV_B*mu;
    for(short i=0;i<A.n;i++)for(short j=0;j<C.n;j++){
     Label a=A.a[i],c=C.a[j];double sum=a.f+c.f;
     auto join=[&](Label x,Label y,int d,short split,double f){
      int b=max(int(x.L),y.L-d),u=min({int(x.H),y.H-d,N-size});
      if(b>u)return;
      f+=e(x.y,y.x);
      Label z{f,x.x,y.y,(short)b,(short)u,split,i,j};
      if(b<=L&&u>=L){
       int left=s.at(L-1),right=s.at(R);
       double v=f-orig+e(left,x.x)-e(left,s.p[L])+e(y.y,right)-e(s.p[R-1],right)+dp[r+1];
       if(v>dp[l]+1e-11)dp[l]=v,rgt[l]=r,picked[l]=z;
      }
      t.offer(z,cap);
     };
     if(a.h||c.h)join(a,c,k-L,h,sum);
     if(minp[h][r]<l)join(c,a,R-k,-h,sum-fee);
    }
   }
  }
 }
 if(dp[0]<1e-11)return 0;
 auto out=s.p;
 int pos=0,swaps=0;
 auto emit=[&](auto&&self,int a,int b,Label z)->void{
  if(!z.h){for(int k=q[a];k<q[b];k++)out[pos++]=s.p[k];return;}
  int h=abs(z.h);
  auto A=[&](){self(self,a,h,S[a][h-a].a[z.i]);};
  auto C=[&](){self(self,h,b,S[h][b-h].a[z.j]);};
  if(z.h<0)C(),A(),swaps++;else A(),C();
 };
 for(int a=0;a<m;a++)if(rgt[a]){
  int b=rgt[a];pos=q[a];emit(emit,a,b,picked[a]);a=b;
 }
 double old=s.F();considerRoute(s,out);
 return s.F()>old?swaps:0;
}
