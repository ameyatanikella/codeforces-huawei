// Short restricted anneals. Hold the remaining order fixed during a pulse,
// then restore the best penalized permutation reached inside the interval.
struct Focused{
 int mode=0,l=0,r=0,len=96;
 bool active=false,locked=false;
 double period=.016,duty=.52,next=.53,at=0,end=0,heat=1.35,cold=.68,bias=.5;
 int starts=0,updates=0,restores=0,origin=0,stride=0;
 State champ;
 double high=0,pay=1.,per=.1;
 void begin(const State&s,WindowPenalty&w,RNG&g,double f,double a,double b){
  int m=min(N,max(18,int(len*(.75+g.uni()*.5))));
  if(mode&1){
   if(!starts||origin+m>N)origin=(g.range(4)?0:g.range(N-m+1));
   l=origin;origin+=max(1,m*2/3);
  }else{
   l=g.range(N-m+1);
   if((mode&2)&&BADN&&g.uni()<bias)l=clamp(s.pos[BADA[g.range(BADN)]]-g.range(m),0,N-m);
  }
  r=l+m;active=true;locked=mode&8;
  starts++;at=f;end=f+period*duty;next=f+period;
  pay=a;per=b;champ=s;
  high=s.F()-(pay-1)*s.cost*INV_B-per*w.total;
 }
 void visit(State&s,WindowPenalty&w,bool stop){
  double now=s.F()-(pay-1)*s.cost*INV_B-per*w.total;
  if(now>high){++updates;champ=s;high=now;}
  if(!stop)return;
  if(!(mode&4)&&now+1.e-12<high){
   restores++;s=champ;
   w.init(s);w.prefix[0]=0;
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];
  }
  active=locked=false;
 }
 int pick(const State&s,int u,unsigned bits)const{
  if((mode&16)&&s.pos[u]>=l&&s.pos[u]<r)return u;
  return s.p[l+((bits*(r-l))>>16)];
 }
 double factor(double f)const{
  double q=clamp((f-at)/(end-at),0.,1.);
  return heat+(cold-heat)*q;
 }
} front;
