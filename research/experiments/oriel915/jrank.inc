 double rank(const State&s,int u,int v) {
  if(s.pos[u]+1==s.pos[v])return -8.;
  auto f=prices(s,u,v);
  double w=(sv(u,v)*s.invQG-.002*rv(u,v))*scale;
  double gap=w-(res[u]+bid[v])*scale;
  double ox=oldOut[u],ix=oldIn[v];
  auto cap=[](double q){return clamp(q,-1.,2.);};
  // Both endpoints' previous partners matter. A weak incumbent near an
  // otherwise expensive endpoint is often worth displacing.
  double q=1.23*w+3.45*gap-10.2*max(0.,gap)+5.38*clamp(gap,-.45,.45);
  q-=.63*ox+.58*ix+2.2*clamp(ox+ix,-.7,.7);
  q-=.63*min(2.,scale*tax[u][v])+.16*min(1.,5*scale*tax[u][v]);
  q-=.91*cap(f.meeting)+2.93*clamp(f.meeting,0.,.25);
  q-=.79*cap(f.cut)+.31*cap(f.avoid)+.17*cap(f.low)+.40*cap(f.high);
  q-=.75*min(1.,f.proximity/95)+.30*min(1.,f.proximity/12);
  q-=1.16*min(1.,f.hard/20)+1.14*(f.hard>0.);
  q-=.21*min(1.,f.side/16)+.73*min(1.,f.far/50)+.20*f.diag;
  q-=.37*min(1.,f.slack/100)+1.08*min(1.,f.simple/18);
  q-=.16*min(1.,f.tension/40)+.43*(f.side>0.);
  return q;
 }
 int ni[505],row[505][24];
 void prepare(){
  for(int v=0;v<N;v++){
   int n=0;double vals[24];
   for(int u=0;u<N;u++){
    if(weight[u][v]<-1.e6)continue;
    double q=weight[u][v]-alpha*res[u];int j=min(n,23);
    if(n==24&&q<=vals[23])continue;
    while(j&&vals[j-1]<q)vals[j]=vals[j-1],row[v][j]=row[v][j-1],--j;
    vals[j]=q;row[v][j]=u;n=min(n+1,24);
   }
   ni[v]=n;
  }
 }
 void incoming(const State&s,int v,int*dest,int&size){
  int n=0;double vals[12];
  for(int t=0;t<ni[v];t++){
   int u=row[v][t];
   double q=rank(s,u,v)+.31*(t==0);
   int j=min(11,n);
   if(n==12&&q<=vals[11])continue;
   while(j&&vals[j-1]<q)vals[j]=vals[j-1],dest[j]=dest[j-1],--j;
   vals[j]=q;dest[j]=u;n=min(n+1,12);
  }
  size=n;
 }
