// Assign half of every token pair to each job. An arriving edge gets
// half the outgoing change at the tail and half the incoming change
// at the head. Use differences from an exponentially smoothed past.
struct Marginal {
 struct Record {double out,in;};
 Record avg[505]={};
 float value[505][505]={};
 int seen=0;
 bool live=false;
 void learn(const State&s, const WindowPenalty&w,double pressure,double frac){
  live=frac>=BEGAN&&frac<UNTIL;
  if(!live)return;
  double q=s.invQG,inv=1./(.001+38.*min(.01,q));
  double Y[505]={};
  for(int j=0;j<N;j++){
   int u=s.p[j];
   ll pairs=s.PO[j]*PIN[u]+O[u]*(s.PP[N]-s.PP[j+1]);
   Y[u]=-.5*INV_B*BILL*pairs-CHARGE*pressure*w.D[j];
  }
  double rho=seen?RATE:1.;
  for(int k=0;k<=N;k++){
   int a=k?s.p[k-1]:N,b=k<N?s.p[k]:N;
   double e=(a!=N&&b!=N?sv(a,b)*q-.002*rv(a,b):0.)-res[a]-bid[b];
   double tail=LINK*e+Y[a],head=LINK*e+Y[b];
   double x=tail-avg[a].out,y=head-avg[b].in;
   avg[a].out+=rho*x;avg[b].in+=rho*y;
   if(seen){
    float &v=value[a][b];
    v+=STEP*(clamp(inv*(SIDE*x+(1.-SIDE)*y),-CAP,CAP)-v);
   }
  }
  ++seen;
 }
} feedback;
