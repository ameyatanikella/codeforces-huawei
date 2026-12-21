// Learn how likely a candidate arc is to appear in another strong route.
// All features come from this instance before the first reversal. A model
// supplies a fixed preference only. Feasibility and scoring are unchanged.
struct Cedar{
 static constexpr int K=24;
 struct Edge{int all=0,late=0,runs=0,last=0;};
 Edge obs[505][505];
 double sum[505],sq[505];
 int tick=0,last=0;
 bool frozen=false;
 void see(const State&s,double phase,long it){
  if(frozen||phase<.012||it%2048)return;
  ++tick;last+=phase>=.14;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   sum[u]+=i;sq[u]+=i*i;
   if(i+1>=N)break;
   Edge&a=obs[u][s.p[i+1]];
   a.all++;a.late+=phase>=.14;
   a.runs+=a.last+1!=tick||!a.last;a.last=tick;
  }
 }
 struct Row{float x[K];};
 Row features(const State&s,int u,int v) const{
  const Edge&a=obs[u][v];
  const double unit=.001+38*min(.01,s.invQG);
  const double gain=(sv(u,v)*s.invQG-.002*rv(u,v))/unit;
  const int i=s.pos[u],j=s.pos[v];
  double costU=((s.PO[j]-s.PO[i])*PIN[u]-(s.PP[j]-s.PP[i])*O[u])*(INV_B/unit);
  double costV=((s.PO[i+1]-s.PO[j])*PIN[v]-(s.PP[i+1]-s.PP[j])*O[v])*(INV_B/unit);
  double cu=clamp(costU,-1.,3.),cv=clamp(costV,-1.,3.);
  int x=WindowPenalty::distance(u,j-(i<j)),y=WindowPenalty::distance(v,i+(i<j));
  double au=sum[u]/tick,av=sum[v]/tick;
  double dist=abs(au+1-av);
  double sd=sqrt(max(0.,(sq[u]+sq[v])/tick-au*au-av*av));
  double f=a.all/double(tick),g=a.late/double(max(last,1));
  double h=clamp(gain-(res[u]+bid[v])/unit,-4.,1.);
  Row r{};
  r.x[0]=1.;
  r.x[1]=gain;
  r.x[2]=h;
  r.x[3]=max(0.,h);
  r.x[4]=min(2.,tax[u][v]/unit);
  r.x[5]=clamp(min(costU,costV),-1.,3.);
  r.x[6]=max(cu,cv);
  r.x[7]=min(1.,min(x,y)*.15);
  r.x[8]=min(1.,max(x,y)*.15);
  r.x[9]=log1p(abs(i+1-j)*.125);
  r.x[10]=i+1==j;
  r.x[11]=log1p(1000.*f);
  r.x[12]=log1p(1000.*g);
  r.x[13]=f;
  r.x[14]=g;
  r.x[15]=log1p(1000.*a.runs/tick);
  r.x[16]=log1p(dist*.125);
  r.x[17]=log1p(dist/(sd+1.));
  r.x[18]=log1p(sd*.25);
  r.x[19]=a.last/double(tick);
  r.x[20]=a.all==0;
  r.x[21]=f*g;
  r.x[22]=sqrt(f);
  r.x[23]=log1p(a.all/double(1+a.runs));
  return r;
 }
 bool ready(double frac)const{return !frozen&&frac>=.248&&tick>=5;}
