// Exchange two non-touching blocks of unequal or equal length.
// The four new links decompose into two independent pairs of crossed cuts.
static void exchange(State&s,double stop,int r){
 static double g[505][505];
 auto edge=[&](int i,int j){
  return sv(s.at(i-1),s.at(j))*s.invQG-.002*rv(s.at(i-1),s.at(j));
 };
 while(elapsed()<stop){
  for(int i=0;i<=N;i++){
   for(int j=i+1;j<=N;j++)
    g[i][j]=edge(i,j)+edge(j,i)-edge(i,i)-edge(j,j);
  }
  double top=1e-12;
  Move best;
  for(int a=0;a<N-2&&elapsed()<stop;a++){
   int lim=hi[s.p[a]]-a;
   for(int c=a+2;c<N&&c-a<lim+r;c++){
    if(lo[s.p[c]]>a)continue;
    for(int b=max(a+1,c+1-lim);b<c&&b<=a+r;b++){
     int h=min({b+lim,c+r,N});
     ll x=s.PP[c]-s.PP[a],y=s.PO[c]-s.PO[a];
     for(int d=c+1;d<=h;d++){
      ll dc=(s.PO[d]-s.PO[b])*x-(s.PP[d]-s.PP[b])*y;
      if(g[a][c]+g[b][d]-dc*INV_B<=top)continue;
      Move m{2,a,b,d-1,0,0,c,dc};
      if(!fourFeas(s,m))continue;
      auto cross=[&](int i,int j){
       int u=s.at(i-1),v=s.at(j-1),p=s.at(i),q=s.at(j);
       unsigned k=sr(u,q),l=sr(v,p),t=sr(u,p),z=sr(v,q);
       m.dGi+=int((k&131071)+(l&131071))-int((t&131071)+(z&131071));
       m.dEi+=int((k>>17)+(l>>17))-int((t>>17)+(z>>17));
      };
      cross(a,c);cross(b,d);
      double f=deltaF(s,m,1);
      if(f>top)best=m,top=f;
     }
    }
   }
  }
  if(!best.type)return;
  applyMove(s,best);
  if(validOrder(s.p)&&fullCost(s.p)<=B&&scoreF(s.p)>BEST_F)offerBest(s);
  else return;
 }
}
