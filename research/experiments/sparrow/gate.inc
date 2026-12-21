// Prioritize repairs by their predicted probability of completing.
// Only the original objective and the window penalty decide acceptance.
struct Filter{
 int mode=0;
 double boundary=0,weights[38]={},part=0;
 void tune(){
  mode=atoi(envs("MODE","0"));
  int fit=mode&3;fit+=(mode&4?8:mode&8?4:12);
  int top=mode&16?0:mode&32?1:mode&64?3:mode&128?4:mode&256?5:2;
  boundary=gateLevel[fit][top];
  copy_n(gateBeta[fit],38,weights);
 }
 bool select(const State&s,const Move&m,double raw,double coin,double frac,double invT,double price,double bump,bool paid){
  if(mode&512&&paid)return true;
  if(mode&1024&&frac<origin)return paid;
  if(mode&2048&&!paid)return false;
  if(raw+coin<bump-1.78*scal)return false;
  auto loss=[&](int i,int j){
   if(i<0||j==N)return 0.;
   int x=s.p[i],y=s.p[j];unsigned q=junction[x][y];
   return (res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*.000002)/scal;
  };
  int a=m.a,b=m.b,c=m.c+1;
  double d0=loss(a-1,b),d1=loss(b-1,c),d2=loss(c-1,a);
  double h=max({d0,d1,d2}),l=min({d0,d1,d2}),g=d0+d1+d2-h-l;
  double q=(raw+coin-(mode&4096?bump:0))/scal;
  auto w=weights;
  double key=w[0]+frac*w[1]+w[2]/(invT*scal)+w[3]*min(1.,coin/scal)+w[4]*min(2.,q)+w[7]*h+w[8]*g+w[12]*clamp(m.dC*price*INV_B/scal,-1.,1.)+w[37]*(frac>=origin);
  if(mode&12)key+=w[9]*l+w[14]*double(c-a)/N+w[16]*(min(c-b,b-a)==1);
  if(mode&8){
   double t0=loss(a-1,a),t1=loss(b-1,b),t2=loss(c-1,c);
   double after=q-((mode&4096)?0:bump/scal);
   key+=w[6]*clamp(after+h,-1.,1.)+w[13]*clamp(after+h,-.20,.20)+w[15]*min(1.,min(c-b,b-a)/6.)+w[17]*max({t0,t1,t2})+w[18]*min({t0,t1,t2})+w[28]*clamp(bump/scal,-1.,1.);
   auto support=[&](int a,int b){
    if(a<0)return false;
    int u=s.p[a],v=b==N?N:s.p[b];
    for(int j=0;j<recent.count;j++)if(recent.next[u][j]==v)return true;
    return false;
   };
   key+=w[24]*(support(a-1,b)||support(b-1,c)||support(c-1,a))+w[25]*(support(a-1,a)||support(b-1,b)||support(c-1,c));
  }
  if(mode&8192)key+=paid?1.4:-1.;
  if(mode&16384)key+=frac-.5;
  if(mode&32768)key+=.7-1.4*frac;
  if(mode&65536){
   double target=(mode&131072)?.56:(mode&262144)?1.46:.91;
   if(mode&524288&&frac<.34)target*=.6;
   if(mode&1048576&&frac>=.74)target*=1.35;
   bool accept=key>=boundary;
   boundary=clamp(boundary+.0022*(accept-target*paid),-6.,2.);
   return accept;
  }
  return key>=boundary;
 }
} filter0;
