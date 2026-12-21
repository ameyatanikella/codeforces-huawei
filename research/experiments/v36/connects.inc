 double bonus=atof(envs("BONUS",".51")),cutFee=atof(envs("CUT",".094"));
 double rateP=atof(envs("RATE",".26")),gapPenalty=atof(envs("DIST",".17")),hedge=atof(envs("DECAY",".87"));
 int depthC=atoi(envs("DEPTH","2")),modeC=atoi(envs("WHAT","1"));
 float earn[M][M],dist[M][M],one[M][M];
 void anticipate(int m){
  double inv=INV_B/unit;
  for(int i=0;i<=m;i++)for(int j=0;j<=m;j++){
   double g=value[i][j];
   int k=i==m?0:i+1;
   if(j!=k){
    auto&l=job[i];auto&r=job[j];
    if(i==j||(i!=m&&j!=m&&(r.early>l.late+l.len||l.early+l.len>r.late||l.pred.has(j))))g=-8;
    else{
     ll a=po[j]-po[k],b=pp[j]-pp[k];
     double y=i==m?10.:(a*l.p-b*l.o)*inv;
     double z=j==m?10.:(b*r.o-a*r.p)*inv;
     double q=j==m?0.:max({0,r.early-pi[k],pi[k]-r.late});
     double t=i==m?0.:max({0,l.early+l.len-pi[j],pi[j]-l.late-l.len});
     g-=gapPenalty*abs(pi[k]-pi[j])/40.;
     g-=min(1.,min(rateP*clamp(y,-1.,2.)+.13*t,rateP*clamp(z,-1.,2.)+.13*q));
    }
   }
   one[i][j]=dist[i][j]=earn[i][j]=clamp(g,-3.,1.5);
  }
  for(int iter=0;iter<depthC;iter++){
   for(int i=0;i<=m;i++){
    Mask x=job[i].pref;
    while(x){
     int j=x.pop();if(one[i][j]<-1.)continue;
     int a=j?j-1:m;
     float bonus=one[i][j]-cutFee,coef=hedge;
     for(int t=0;t<=m;t++)earn[i][t]=max(earn[i][t],bonus+coef*dist[a][t]);
    }
   }
   if(iter+1<depthC)for(int i=0;i<=m;i++)copy_n(earn[i],m+1,dist[i]);
  }
 }
 double advantage(int m,int i,Mask rem){
  if(!rem)return 0.;
  if(!modeC)return earn[i][rem.first()];
  Mask h={rem.a&~(rem.a<<1),rem.b&~((rem.b<<1)|(rem.a>>63))};
  double rate=-2.;
  while(h){
   int j=h.pop();
   rate=max(rate,double(earn[i][j]));
  }
  if(modeC==1)return rate;
  Mask t={rem.a&~((rem.a>>1)|(rem.b<<63)),rem.b&~(rem.b>>1)};
  t.del(m-1);
  if(!t)return rate;
  double f=-2.;int k=rem.first();
  while(t)f=max(f,double(earn[t.pop()][k]));
  return .5*(f+rate);
 }
