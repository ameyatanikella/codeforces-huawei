 int clockMove=100,stamp[65536]={};
 unsigned stateId(ll a,ll b,ll d)const{
  return (a*0x9e3779b97f4a7c15ULL+b*0xd6e8feb86659fd93ULL+d*0x8790f6a1bc12b059ULL)>>48;
 }
 bool recent(const State&s)const{
  return clockMove-stamp[stateId(s.cost+c.change,s.Gi+c.gain,s.Ei+c.risk)]<24;
 }
 int uphill=0,recorded=0,accepted=0,restarts=0;
 double temperature=.074;
 int schedule=0;
 int walk(State&s,RNG&r,double stop){
  State best=s;
  double t0=elapsed(),span=max(1.e-6,stop-t0);
  int since=0,iter=0;
  stamp[stateId(s.cost,s.Gi,s.Ei)]=++clockMove;
  double w=0.,temp=temperature;
  while(true){
   if(!(iter++&63)){
    w=(elapsed()-t0)/span;if(w>=1.)break;
    temp=temperature*pow(.15,w);
    if((schedule&1))temp*=.72+.5*(1.-fmod(6*w,1.));
   }
   if((schedule&2)&&since>(N/3+10)){
    s=best;init(s,r);since=0;++restarts;
   }
   threshold=expected=temp>0?max(-.65,log(max(1e-8,r.uni()))*temp)*q.unit:1.e-12;
   int root=r.range(N+1);
   if((schedule&4)&&r.range(3)){
    for(int i=0;i<4;i++){
     int k=r.range(N+1);
     if(q.gap[c.out[k]][c.in[k]]>q.gap[c.out[root]][c.in[root]])root=k;
    }
   }
   if(!chain(root,r.range(2)))continue;
   double old=s.F();
   if(commit(s)){
    ++accepted;++since;uphill+=old<s.F();
    stamp[stateId(s.cost,s.Gi,s.Ei)]=++clockMove;
    if(s.F()>best.F()+1.e-12)best=s,since=0,++recorded;
   }
   init(s,r);
  }
  s=best;
  return recorded;
 }
