struct Purse{
 int mode;
 double c[505],p[505],bas[505],bb[505];
 void fresh(){
  copy_n(res,N,bas);copy_n(bid,N,bb);copy_n(res,N,c);copy_n(bid,N,p);
 }
 void reset(){copy_n(bas,N,res);copy_n(bb,N,bid);}
 void sample(const State&s){
  double step=mode&4?.15:mode&8?.012:.05;
  double blend=mode&2?.92:mode&16?.25:.60;
  double damp=mode&32?.0:.1;
  for(int i=1;i<N;i++){
   int u=s.p[i-1],v=s.p[i];
   unsigned q=junction[u][v];
   double signal=(q&524287)*.001*s.invQG-(q>>19)*.000002;
   double err=signal-c[u]-p[v];
   double d=step*clamp(err,-scal,scal);
   double r=.5;
   if(mode&64)r=.5+clamp((bas[u]-bb[v])/scal,-.35,.35);
   c[u]+=r*d+damp*step*(bas[u]-c[u]);
   p[v]+=(1.-r)*d+damp*step*(bb[v]-p[v]);
  }
  double y=(mode&128)?.09*scal:0;
  for(int i=0;i<N;i++){
   res[i]=bas[i]+blend*(c[i]-bas[i])+y*.5;
   bid[i]=bb[i]+blend*(p[i]-bb[i])+y*.5;
  }
 }
 void clear(const State&s,double price){
  int l[505],h[505];double ec[505],ep[505];
  for(int i=0;i<N;i++){
   l[i]=lo[i];h[i]=hi[i];
   for(int x:pred[i])l[i]=max(l[i],s.pos[x]+1);
   for(int y:succ[i])h[i]=min(h[i],s.pos[y]-1);
   ec[i]=ep[i]=-1;
  }
  double w=mode&512?.89:.47;
  for(int u=0;u<N;u++){
   int i=s.pos[u]+1;
   for(int v:preferred[u]){
    int j=s.pos[v];
    if(i==j&&!(mode&1024))continue;
    auto fee=[&](int a,int pos,int prev){
     double cost=((s.PO[pos]-s.PO[prev])*PIN[a]-(s.PP[pos]-s.PP[prev])*O[a])*INV_B*price;
     int k=pos-(pos>prev);
     return min(.62*scal,.13*scal*max({0,l[a]-k,k-h[a]}))+clamp(cost,-.4*scal,1.2*scal);
    };
    unsigned q=junction[u][v];
    double reward=(q&524287)*.001*s.invQG-(q>>19)*.000002;
    double val=reward-w*min(fee(u,j,i-1),fee(v,i,j))-.13*scal*abs(i-j)/N;
    ec[u]=max(ec[u],val-bid[v]);ep[v]=max(ep[v],val-res[u]);
   }
  }
  double blend=mode&2?.9:.54;
  for(int i=0;i<N;i++){
   if(ec[i]>-.2)c[i]+=.27*(ec[i]-c[i]);
   if(ep[i]>-.2)p[i]+=.27*(ep[i]-p[i]);
   res[i]=bas[i]+blend*clamp(c[i]-bas[i],-.6*scal,.6*scal);
   bid[i]=bb[i]+blend*clamp(p[i]-bb[i],-.6*scal,.6*scal);
  }
 }
} purse;
