// Advance a small population in equal simulated-temperature intervals.
// Resample at interval boundaries and keep the best legal answer globally.
struct Selection{
 int mode=0,slot=-1,row=0,count=0;
 double high=-1.e50;
 struct Gene{
  State s;
  double adj,control,ema;
  bool reversed;
  void save(const State&q,double a,double c,double e){
   s=q;adj=a;control=c;ema=e;reversed=mirrored;
  }
  void face(){
   if(reversed!=mirrored){
    reverse(s.p.begin(),s.p.end());s.rebuild(0,N-1);reversed=mirrored;
   }
  }
 } family[5],peak;
 long trials=0,replaced=0,verified=0,records=0;
 int width()const{return mode&1?2:mode&2?4:3;}
 int stages()const{return mode&4?3:mode&8?12:6;}
 double open()const{return mode&16?.18:mode&32?.475:.325;}
 double close()const{return mode&64?.70:mode&128?.947:.827;}
 double before()const{return open()*(mode&256?.56:mode&512?1.:.806);}
 double after()const{return 1.-(1.-close())*(mode&1024?1.7:.78);}
 double rank(const State&s,const WindowPenalty&w,double price,double pressure){
  double cost=s.F()-(price-1.)*s.cost*INV_B;
  if(!w.freeAll)for(int j=0;j<N;j++)cost-=w.multiplier[s.p[j]]*w.distance(s.p[j],j)*pressure;
  if((mode&2048)&&relief.strength)for(int j=1;j<N;j++)cost+=relief.rebate[s.p[j-1]][s.p[j]];
  return cost;
 }
 void verify(const State&s,const WindowPenalty&w){
  ++verified;ll g,e;fullGEi(s.p,g,e);
  if(g!=s.Gi||e!=s.Ei||s.cost!=fullCost(s.p)||s.cost>B)abort();
  int p=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   if(s.pos[u]!=i||w.distance(u,i)>8)abort();
   for(int x:pred[u])if(s.pos[x]>=i)abort();
   p+=w.distance(u,i)*w.multiplier[u];
   if(w.total&&p!=w.prefix[i+1])abort();
  }
  if(p!=w.total)abort();
 }
 double walk(double f,State&s,WindowPenalty&w,double &a,double&c,double&e,double price,double pressure,double invT,bool&changed){
  if(!mode)return f;
  double low=open(),hi=close(),start=before(),finish=after();
  if(f<start)return f*low/start;
  double tail=hi+(1.-hi)*(f-finish)/(1.-finish);
  if(row==stages())return tail;
  int m=width();
  int total=stages()*(m+(mode&4096?m-1:0));
  if(mode&4096)total=0;
  if(mode&4096)for(int j=0;j<stages();j++)total+=max(2,m-j*m/stages());
  auto size=[&](int j){return mode&4096?max(2,m-j*m/stages()):m;};
  double x=(f-start)/(finish-start)*total;
  if(slot<0){
   for(int j=0;j<m;j++)family[j].save(s,a,c,e);
   slot=0;peak=family[0];
  }
  bool turnOver=x>=count+1||f>=finish;
  if((!(mode&8192)&&x-count>.55)||turnOver){
   double q=s.F()-(price-1.)*s.cost*INV_B-pressure*w.total;
   if(q>high){peak.save(s,a,c,e);high=q;}
  }
  if(turnOver){
   ++count;++trials;
   if(mode&65536)verify(s,w);
   if(mode&16384)family[slot].save(s,a,c,e);
   else family[slot]=peak;
   if(++slot>=size(row)||f>=finish){
    int order[5];double value[5];
    int n=size(row);
    for(int i=0;i<n;i++){
     order[i]=i;family[i].face();
     value[i]=rank(family[i].s,w,price,pressure);
     for(int j=i;j>0&&value[order[j]]>value[order[j-1]];j--)swap(order[j],order[j-1]);
    }
    if(f>=finish)row=stages();else ++row;
    slot=0;
    int b=order[0],t=order[n-1];
    if(row==stages()){
     if(b)family[0]=family[b];
     if(!(mode&32768)&&BEST_F>=value[b])family[0].save(BEST,a,c,e);
    }else{
     if(!(mode&131072)&&(value[b]-value[t]>(mode&262144?5.:mode&524288?0.:1.4)/invT)){
      family[t]=family[b];++replaced;
      family[t].adj=min(1.,family[t].adj+(mode&1048576?.39:.15));
     }
     if((mode&4096)&&size(row)<n&&b>=size(row))family[t<size(row)?t:0]=family[b];
    }
   }
   auto&g=family[slot];g.face();s=g.s;a=g.adj;c=g.control;e=g.ema;
   w.init(s);w.prefix[0]=0;
   for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
   w.total=w.prefix[N];high=-1.e50;changed=true;
   if(!w.total)offerBest(s);
   if(mode&65536)verify(s,w);
  }
  if(row==stages())return max(hi,tail);
  return low+(hi-low)*(row+clamp(x-count,0.,1.))/stages();
 }
} population;
