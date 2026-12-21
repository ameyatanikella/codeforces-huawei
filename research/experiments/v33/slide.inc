// Move a block across a specific early/late job. The job itself and its
// neighbours travel together. Scan gaps from near to far, accumulating
// the penalty for the one extra position crossed at each step.
static bool slide(const State&s,const WindowPenalty&w,RNG&r,Move&m,double T,double price,double pressure,int span,int tries,double fuzz){
 int at=upper_bound(w.prefix,w.prefix+N+1,r.range(w.total))-w.prefix-1;
 bool plus=at<w.LOK[at];
 int d=w.D[at]/w.weight[at];
 int width=d+(span?r.range(span):0),side=plus?N-at-1:at;
 if(width>side)return false;
 int src=-1;
 double best=-1e90,t=s.invQG*.001;
 auto val=[&](int x,int y){
  uint32_t e=sr(x,y);return (e&131071)*t-(e>>17)*2.e-6;
 };
 for(int h=0;h<tries;h++){
  int a=(plus?at+1:0)+r.range(side-width+1),b=a+width;
  int x=s.p[a],y=s.p[b-1],u=s.at(a-1),v=s.at(b);
  if(plus?lo[x]>at+2:hi[y]<at-2)continue;
  double merit=val(u,v)-val(u,x)-val(y,v);
  if(merit>best)best=merit,src=a;
 }
 if(src<0)return false;
 int a=src,b=a+width,U=s.p[a],V=s.p[b-1];
 int limit=plus?0:N;
 for(int j=a;j<b;j++){
  int u=s.p[j];
  if(plus){
   limit=max(limit,lo[u]-j+a-1);
   for(int v:pred[u])if(s.pos[v]<a)limit=max(limit,s.pos[v]+1);
  }else{
   limit=min(limit,hi[u]-j+b+1);
   for(int v:succ[u])if(s.pos[v]>=b)limit=min(limit,s.pos[v]);
  }
 }
 double P=price*INV_B*(s.PP[b]-s.PP[a]),Q=price*INV_B*(s.PO[b]-s.PO[a]);
 int diff=0,k=plus?a:b,step=plus?-1:1,winner=-1;
 best=-1.e99;
 unsigned off=r.next()&65535;
 while(plus?k>limit:k<limit){
  int j=plus?k-1:k;k+=step;
  int dist=WindowPenalty::distance(s.p[j],j-step*width);
  if(dist>8)break;
  diff+=dist*w.weight[j]-w.D[j];
  if(plus?j>at:j<at)continue;
  int l=s.at(k-1),u=s.at(k);
  double f=val(l,U)+val(V,u)-val(l,u)-P*s.PO[k]+Q*s.PP[k]-diff*pressure+T*fuzz*shock[(off+k)&65535];
  if(f>best)best=f,winner=k;
 }
 if(winner<0)return false;
 m.a=min(a,winner);m.b=plus?a:b;m.c=max(b,winner)-1;deltaBlock(s,m);
 return true;
}
