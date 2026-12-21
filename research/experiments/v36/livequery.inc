 int launches=0,displaced=0,big=0,benefit=0,repairs=0;
 double weight=atof(envs("FACTORQ",".78")),loss=atof(envs("DEBT","1.9"));
 double begin=atof(envs("BEGINQ",".41")),nextTime=begin,lastTime=atof(envs("ENDQ",".97"));
 double expense=0,share=atof(envs("PARTQ",".075")),shifted=0,energy=0;
 void summary(){
  fprintf(stderr,"JOINT %d %lld %lld %d %d %d %d %.6f %.6f %.6f\n",launches,scans,recur,displaced,big,benefit,repairs,expense,shifted,energy);
 }
 bool intervene(State&s,WindowPenalty&win,RNG&rng,double price,double pressure,double invT,double part,double period,double stop){
  double t0=elapsed();if(t0>stop-.002){nextTime=2;return false;}
  ++launches;
  coins0=&rng;w=&win;tariff=price*INV_B;fee=pressure;
  temp=weight/invT;
  int m=min(N,span);
  if(span<500)m=max(2,min(N,m/2+rng.range(m+1)));
  int l=rng.range(N-m+1),r=l+m;
  int i=rng.range(net.n);
  if(pick==1)i=min(i,rng.range(net.n));
  if(pick==2)i=max(i,rng.range(net.n));
  int q[505];int c=0;
  for(int k=0;k<N;k++){
   int u=net.p[i][k];
   if(l<=s.pos[u]&&s.pos[u]<r)q[c++]=u;
  }
  solve(s,l,r,s.p.data()+l,q,rng.range(2));
  auto update=[&](){
   if(solution.empty())abort();
   if(solution==s.p)return false;
   displaced++;int penalty=0,diff=0;
   for(int k=0;k<N;k++){
    int u=solution[k],d=WindowPenalty::distance(u,k);
    if(d>8)abort();
    penalty+=win.multiplier[u]*d;
    diff+=s.at(s.pos[u]+1)!=(k+1<N?solution[k+1]:-1);
   }
   State v;v.init(solution);if(v.cost>B)return false;
   for(int x=0;x<N;x++)for(int y:pred[x])if(v.pos[y]>=v.pos[x])abort();
   double d=v.F()-s.F()-(price-1.)*(v.cost-s.cost)*INV_B-pressure*(penalty-win.total);
   if(d*invT < -loss*coins[rng.next()&4095])return false;
   benefit+=d>0;big+=diff>=8;repairs++;energy+=d*invT;shifted+=diff;
   s=std::move(v);
   win.init(s);for(int k=0;k<N;k++)win.prefix[k+1]=win.prefix[k]+win.D[k];win.total=win.prefix[N];
   if(win.total!=penalty)abort();
   if(!win.total)offerBest(s);
   return true;
  };
  bool ok=update();
  double dt=elapsed()-t0;
  expense+=dt;nextTime=part+dt*period*(lastTime-begin)/share;
  return ok;
 }
