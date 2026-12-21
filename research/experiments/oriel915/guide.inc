 // Track recently used joins from a moving segment of the search.
 // A sliding history avoids repeatedly penalizing links that disappeared.
 struct Edge{short u,v;};
 static constexpr int T=32;
 Edge path[T][505];
 int count=0,index=0;
 float tenure[505][505];
 int mode=0;double charge=0.,bias=0.,end=.91,start=.15;
 void stamp(const State&s,double frac,double th){
  if(!strength||!mode||frac<start||frac>end+.06)return;
  int i=index++%T;
  if(index>T)for(int k=0;k+1<N;k++){
   auto a=path[i][k];tenure[a.u][a.v]-=1;
  }
  for(int k=0;k+1<N;k++){
   int u=s.p[k],v=s.p[k+1];if(mirrored)swap(u,v);
   path[i][k]={short(u),short(v)};tenure[u][v]+=1.;
  }
  ++count;
 }
 void penalize(const State&s,double frac,double th){
  if(!mode||!count)return;
  double f=clamp((end-frac)*8.,0.,1.)*clamp((frac-start)*10.,0.,1.);
  double cost=charge*f*((mode&8)?th:unit);
  if(mode&16)cost*=.75+1.25*cos(120*frac);
  int n=min(count,T);
  for(int i=0;i<n;i++)for(int k=0;k+1<N;k++){
   auto a=path[i][k];
   float hits=tenure[a.u][a.v];
   if(hits<0.)continue;
   tenure[a.u][a.v]=-hits;
   int u=a.u,v=a.v;if(mirrored)swap(u,v);
   double m=hits/n;
   unsigned q=junction[u][v];
   double weak=(res[u]+bid[v]-(q&524287)*slope+(q>>19)*.000002)/unit;
   double weight=1.;
   if((mode&7)==2)weight=clamp(.35+weak*2.5,0.,2.);
   if((mode&7)==3)weight=clamp(1.-weak*2.,.2,2.);
   if((mode&7)==4)weight=clamp((m-.5)*4.,-1.,1.);
   if((mode&7)==5)weight=2*(1-m);
   if((mode&7)==6)weight=clamp(1.-weak*2.-m,-1.,1.);
   if((mode&7)==7)weight=clamp(1.-weak*3.,0.,2.)*(m<.4?-1.:1.);
   rebate[u][v]-=float(cost*weight*(m+bias));
  }
  for(int i=0;i<n;i++)for(int k=0;k+1<N;k++){
   auto a=path[i][k];tenure[a.u][a.v]=fabs(tenure[a.u][a.v]);
  }
 }
