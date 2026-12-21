// At a history refresh, estimate which current links are likely to disappear.
// The instantaneous price and the persistence term are separately observable.
static double dropRisk[505],adjacentRisk[505];
static int chooseBreaks=atoi(envs("BREAKS","1")),useDual=atoi(envs("PAIRMODEL","0"));
static double gapPrice=atof(envs("DROPFACTOR","1")),ageWeight=atof(envs("AGEWEIGHT","1"));
static double beginBreak=atof(envs("BEGINBREAK",".18")),endBreak=atof(envs("ENDBREAK",".995"));
static double fixedShare=atof(envs("SPREAD",".58"));
static RNG splitNoise(28375213);
static void riskScores(const State&s,double step,const WindowPenalty&w){
 int n=recent.count,k=n==16?recent.slot:0;
 double r=1./(.001+38*min(.01,s.invQG));unsigned prev=0;double preceding=0.;
 for(int i=0;i+1<N;i++){
  int a=s.p[i],b=s.p[i+1];unsigned m=0;
  for(int j=0;j<n;j++)if(recent.next[a][(j+k)&15]==b)m|=1u<<j;
  int f=__builtin_popcount(m);
  double x=(sv(a,b)*s.invQG-.002*rv(a,b))*r;
  double loose=clamp(max(0.,BESTV[a]*r-x)+gammaX*bid[b]*r,-2.,2.);
  double regret=clamp((res[a]+bid[b])*r-x,-2.,2.);
  double area=min({i-lo[a],hi[a]-i,i+1-lo[b],hi[b]-i-1});
  double p=1.*f/n,fee=min(2.,tax[a][b]*r),miss=min(3,w.D[i]+w.D[i+1])/3.;
  double z;
  if(!useDual){
   z=.891317-.465556*(step-.5)+ageWeight*(-4.585489*p+.877322*(f==0)-.383642*(f==n))
     -.327806*clamp(x,-2.,2.)+.183403*min(1.,rv(a,b)*4)+.218499*regret+.278807*loose
     +1.448902*fee+1.102526*miss-.000376*(area<3)-.124360*clamp(area*.02,-.2,1.)
     +.0048*__builtin_popcount(m&~(m<<1));
   dropRisk[i]=z;
  }else if(useDual==2)dropRisk[i]=1.2-.398*(step-.5)-4.958*p+.961*(f==0)-.544*(f==n);
  else{
   z=.236528-.306108*(step-.5)+ageWeight*(-3.84992*p+.851455*(f==0)-.374294*(f==n))
      -.467519*clamp(x,-2.,2.)+.174374*min(1.,rv(a,b)*4)+.284105*regret+.328207*loose
      +1.440307*fee+1.080518*miss-.012479*(area<3)-.115724*clamp(area*.02,-.2,1.)
      +.014112*__builtin_popcount(m&~(m<<1));
   double c=adjacentRisk[i]=exp(1.161308-1.486401*__builtin_popcount(m^prev)/n);
   double z1=exp(z)*(1.-preceding+preceding*c);
   preceding=dropRisk[i]=z1/(z1+1.);prev=m;
  }
 }
 if(useDual==1){
  double q=0;
  for(int i=N-2;i>=0;i--){
   double h=dropRisk[i],v=i==N-2?h:h*adjacentRisk[i+1];
   q=h+(v/(1.-h+v)-h)*q;
   dropRisk[i]=log(q/(1-q));
  }
 }
}
