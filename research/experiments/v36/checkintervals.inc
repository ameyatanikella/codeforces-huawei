static Intervals trial;
static long long cases=0,all=0,admitted=0,rotationCount=0,three=0,chosen=0,wide=0,real=0;
static void checkIntervals(int seedNo,int n,int count){
 State s=generateCase(n,seedNo,false);
 WindowPenalty w;w.freeAll=seedNo%12==0;
 for(int k=0;k<N*2;k++){
  int j=randomBits.range(N-1);swap(s.p[j],s.p[j+1]);
  if(!precedence(s.p)||WindowPenalty::distance(s.p[j],j)>8||WindowPenalty::distance(s.p[j+1],j+1)>8)
   swap(s.p[j],s.p[j+1]);
 }
 s.init(vector<int>(s.p));
 for(int j=0;j<N;j++)w.multiplier[j]=4+randomBits.range(17);
 w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
 w.total=w.prefix[N];assertState(s,w);
 for(double&v:shock)v=(randomBits.range(32000)-10000)/10000.;
 for(int z=0;z<count;z++){
  bool small=N<=12;int h=N,l=0;
  if(z%3){l=randomBits.range(N-1);h=l+1+randomBits.range(N-l);}
  int width=1+randomBits.range(Intervals::W);
  if(z%4==1)width=Intervals::W;
  unsigned seed=randomBits.next();
  double heat=z%2?.001:0,price=1.42,pressure=.00019;
  B=s.cost+(z%3==1?randomBits.range(20000):1000000000000000LL);INV_B=1./B;
  double best=-1e50;
  auto val=[&](const vector<int>&p){
   double result=0;
   for(int i=-1;i<N;i++){
    int x=i<0?N:p[i],y=i+1==N?N:p[i+1];
    result+=heat*shock[((seed^unsigned(509*x+y))*2654435769u)>>16];
   }
   return result;
  };
  auto base=val(s.p);
  auto assess=[&](const vector<int>&p){
   int t=checkPenalty(p,w);
   if(t==w.forbidden||!precedence(p))return -1.e80;
   ll g=0,e=0;fullGEi(p,g,e);
   return (g-s.Gi)*.001*s.invQG-(e-s.Ei)*.000002-(fullCost(p)-s.cost)*price*INV_B-(t-w.total)*pressure+val(p)-base;
  };
  if(small){
   ++cases;
   auto p=s.p;
   auto dfs=[&](auto&&self,int a)->void{
    if(a==h){
      ++all;double res=assess(p);
      if(res>-1.e60)++admitted;
      best=max(best,res);
      return;
    }
    self(self,a+1);
    for(int b=a+2;b<=min(h,a+width);b++)for(int i=a+1;i<b;i++){
     rotate(p.begin()+a,p.begin()+i,p.begin()+b);
     self(self,b);
     rotate(p.begin()+a,p.begin()+b-i+a,p.begin()+b);
    }
   };
   dfs(dfs,l);
  }else ++wide;
  double q=trial.solve(s,w,l,h,width,price,pressure,heat,seed);
  vector<int> p=s.p;copy(trial.out+l,trial.out+h,p.begin()+l);
  double trueValue=assess(p);
  if(q< -1.e-10||abs(q-trueValue)>1.e-9||(small&&abs(q-best)>1.e-9)){
    fprintf(stderr,"Error rep=%d n=%d l=%d h=%d width=%d truth=%.13g opt=%.13g DP=%.13g\n",seedNo,N,l,h,width,trueValue,best,q);abort();
  }
  assert(!!trial.runs==(s.p!=p));rotationCount+=trial.runs;three+=trial.connected>=3;
  ll g=0,e=0;fullGEi(p,g,e);
  double expected=dlogqFast(s.G,s.invQG,(g-s.Gi)*.001)-(e-s.Ei)*.000002-(fullCost(p)-s.cost)*price*INV_B-(checkPenalty(p,w)-w.total)*pressure;
  State a=s;auto v=w;
  bool ok=trial.apply(a,v,l,h,.0012,price,pressure);
  assert(ok==bool(p!=s.p&&fullCost(p)<=B&&expected+.0012>0));assertState(a,v);
  if(ok){assert(a.p==p);chosen++;real+=expected>0;}
 }
}
int main(){
 T_START=chrono::steady_clock::now();
 for(int i=0;i<300;i++)checkIntervals(i,3+randomBits.range(9),9);
 for(int i=0;i<80;i++)checkIntervals(i,!i?500:17+randomBits.range(484),10);
 printf("Verified %lld small decisions, %lld legal of %lld schedules, %lld large, %lld rotations, %lld solutions with adjacent triples, %lld accepted, %lld positive.\n",cases,admitted,all,wide,rotationCount,three,chosen,real);
 assert(chosen>500&&rotationCount>800&&real>100&&three>12);
}
