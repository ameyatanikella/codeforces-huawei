// Search all 4-cut exchanges of two short directed blocks. The best
// two individual relocations can both lose while their joint swap wins.
static void fullBlockSwap(State& s,double stop) {
 if(s.cost>B||N<4)return;
 struct LinkDelta{int gain,risk;};
 static LinkDelta edge[506][506];
 const int radius=9;
 for(bool improved=true;improved&&elapsed()<stop;){
  improved=false;
  for(int a=0;a<N;++a)for(int c=a+1;c<=N;++c){
   int x=s.at(a-1),y=s.at(c-1),v=s.at(a),w=s.at(c);
   uint32_t p=sr(x,w),q=sr(y,v),r=sr(x,v),t=sr(y,w);
   edge[a][c]={int((p&131071)+(q&131071))-int((r&131071)+(t&131071)),
               int((p>>17)+(q>>17))-int((r>>17)+(t>>17))};
  }
  double bestValue=1e-12;
  Move best;
  const double slope=s.invQG*.001;
  for(int a=0;a+2<N&&elapsed()<stop;++a){
   for(int c=a+2;c<N;++c){
    auto first=edge[a][c];
    int lmax=min(c-1,a+radius),rmax=min(N,c+radius);
    int right=N;
    for(int d=c+1;d<=rmax;++d){
     right=min(right,d-1-lo[s.p[d-1]]);
     if(right<c-a)break;
    }
    right=c;
    while(right<rmax&&right-lo[s.p[right]]>=c-a)++right;
    if(right==c)continue;
    ll p=s.PP[c]-s.PP[a],o=s.PO[c]-s.PO[a];
    int left=N;
    for(int b=a+1;b<=lmax;++b){
     left=min(left,hi[s.p[b-1]]-b+1);
     int end=min(right,b+left);
     for(int d=c+1;d<=end;++d){
      auto second=edge[b][d];
      int gain=first.gain+second.gain,risk=first.risk+second.risk;
      ll cost=(s.PO[d]-s.PO[b])*p-(s.PP[d]-s.PP[b])*o;
      double bound=gain*slope-risk*2e-6-cost*INV_B;
      if(bound<=bestValue||s.cost+cost>B)continue;
      Move m;
      m.type=2;m.a=a;m.b=b;m.j=c;m.c=d-1;m.dGi=gain;m.dEi=risk;m.dC=cost;
      double value=deltaF(s,m,1);
      if(value>bestValue&&fourFeas(s,m))bestValue=value,best=m;
     }
    }
   }
  }
  if(bestValue>1e-12){
   applyMove(s,best);
   offerBest(s);
   improved=true;
  }
 }
}
