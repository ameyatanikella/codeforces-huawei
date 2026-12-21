 int phases=atoi(envs("PHASES","5")),width=atoi(envs("WIDTH","640")),back=atoi(envs("BACK","1"));
 double checkpoint=atof(envs("AT","0.48")),step=(.965-checkpoint)/max(1,phases-1);
 double surge=atof(envs("SURGE","0")),startAt=checkpoint;
 int resets=0;double early=0;
 // Bring the latest short batch into the same Trellis. The original
 // snapshots are restored even if solve terminates at its deadline.
 void update(State&s,WindowPenalty&w,double fraction,double deadline,double invDur,double price,double pressure){
  if(!phases||fraction<checkpoint||BEST.p.empty())return;
  --phases;checkpoint+=step;
  int n=net.n,m=min(width,n);
  if(!m)return;
  static short keep[3841][505];
  for(int j=0;j<=m;j++)copy_n(net.p[j],N,keep[j]);
  for(int j=0;j<m;j++)copy_n(net.p[n-m+j],N,net.p[j]);
  net.n=m;
  double f=BEST_F;
  State q=BEST;
  net.solve(q,min(deadline,elapsed()+.022/invDur));
  net.n=n;
  for(int j=0;j<=m;j++)copy_n(keep[j],N,net.p[j]);
  early+=100*(exp(BEST_F)-exp(f))/max(1.,U);
  if((back==1&&BEST_F<=f)||!back)return;
  if(BEST_F-s.F()+double(s.cost-BEST.cost)*(price-1)*INV_B+pressure*w.total>0){
   s=BEST;w.init(s);w.total=0;fill_n(w.prefix,N+1,0);resets++;
  }
 }
 double schedule(double f){
  if(!surge||f<startAt||f>.967)return f;
  double h=(f-startAt)/step;
  return clamp(f+surge*((h-floor(h))-.58),.15,.999);
 }
