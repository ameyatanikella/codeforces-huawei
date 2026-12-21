 int mode=0;
 double next=.155,temp=0,fee=0;
 WindowPenalty *window;
 RNG path{536035717};
 AUDITDATA
 double extra(int a,int b)const{
  return a<0||b<0||!relief.strength||(mode&512)?0.:relief.rebate[a][b];
 }
 // Induction over DP entries. Pick one predecessor proportionally to
 // its total path weight. Its stored sample is already conditional on
 // reaching that entry. The sum uses the larger log weight as origin.
 void mix(double y,int j,double&sum,int&pick){
  if(y<=bad/2)return;
  if(!temp||pick<0){if(y>sum)sum=y,pick=j;return;}
  double d=fabs(y-sum)/temp;
  if(d>48){if(y>sum)sum=y,pick=j;return;}
  double w=exp(-d);
  if((path.uni()*(1+w)<w)!=(y>sum))pick=j;
  sum=max(sum,y)+temp*log1p(w);
 }
 bool visit(State&s,WindowPenalty&w,double invT,double price,double pressure,double stop){
  int span=mode&128?4:3+path.range(24),width=mode&16?4:mode&32?6:5;
  int chunk=mode&256?1:4;
  int policy=mode&2048?2:path.range(3);
  arrange(s,path,width,span,chunk,policy);
  temp=mode&2?0.:(mode&4?1.45:mode&8?.72:1.)/invT;
  window=&w;fee=pressure;
  vector<int> p(N);
  double v=solve(s,p,stop,price);
  if(v<=bad/2||p==s.p||fullCost(p)>B)return false;
  BEFORE
  s.init(p);
  w.init(s);
  w.prefix[0]=0;for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  w.total=w.prefix[N];
  if(!w.total)offerBest(s);
  AFTER
  return true;
 }
