// Compute only after a viable alternate repair has survived the hard checks.
// The first credit is the preexisting ordering score of the move.
struct Prediction{
 float f[44];
 void describe(const State&s,const WindowPenalty&w,const Move&m,int g,double room,double next,double base,double price,double press,int depth){
  int a=m.a,b=m.b,c=m.c+1;
  int x[3]={a?s.p[a-1]:N,s.p[b-1],s.p[c-1]},y[3]={s.p[b],c<N?s.p[c]:N,s.p[a]};
  auto cost=[&](int u,int v){
   if(u==N||v==N)return 0.;
   unsigned e=junction[u][v];
   return (res[u]+bid[v]-(e&524287)*s.invQG*.001+(e>>19)*.000002)/scal;
  };
  double lost[3],old[3],reb[3];
  int bad=0;double hist=0;
  for(int t=0;t<3;t++){
   lost[t]=cost(x[t],y[t]);old[t]=cost(x[t],y[(t+2)%3]);
   reb[t]=relief.rebate[x[t]][y[t]]/scal;
   if(lost[t]>lost[bad])bad=t;
   if(x[t]<N)hist+=trust[x[t]];
  }
  int u=x[bad],v=y[bad],j=(bad+1)%3,k=(bad+2)%3;
  double mx=lost[bad],md=max(lost[j],lost[k]),mn=min(lost[j],lost[k]);
  double weakest=max({old[0],old[1],old[2]});
  int d=w.before(m),delta=w.delta(s,m,d,[](int){return false;});
  unsigned code=memo.mark(s,m);
  auto&cell=memo.saved[code>>16];
  bool known=cell.when&&cell.key==code&&tide.at-cell.when<4800;
  double fee=m.dC*price*INV_B/scal;
  double raw=(next-delta*press)/scal;
  int i=0,small=min(b-a,c-b),span=c-a;
  auto add=[&](double z){f[i++]=float(z);};
  add(base/scal);add(raw);add(mx);add(md);add(mn);add(weakest);
  add(min({old[0],old[1],old[2]}));add(old[0]+old[1]+old[2]);
  add(clamp(fee,-1.,1.));add(min(abs(fee),.8));
  add(delta*press/scal);add(double(d>0));
  add(known&&next<=cell.room+.024*scal);add(known);add(tick-dead[s.p[a]][s.p[c-1]]<timeoutR);
  add(min(1.,small*.17));add(small==1);add(min(1.,span*.025));
  add(min(1.,1.*span/N));add(a==0||c==N);
  add(g==b);add(g==a);add(bad==0);add(bad==1);
  add(min(1.,.45*max(0.,mx-md)));add(reb[bad]);add(reb[j]+reb[k]);
  add(hist/48.);add(u==N?0.:trust[u]/16.);
  add(g==a?bad==0:g==b?bad==1:bad==2);
  add(g==a?bad==2:g==b?bad==0:bad==1);
  add(mx+raw);add(min(0.,mx+raw));add(min(0.,md+raw));
  add(min(0.,mx));add(max(0.,md));add(min(.35,mx));add(min(.30,md));
  add(depth==prevDepth);add(double(depth)/12.);add(next/scal);add(room/scal);
  add(min(.75,extension/scal));
  add((u>=N||v>=N)?0.:double(reply.mem[mirrored?v:u][mirrored?u:v].way[0].when>0));
  if(i!=44)abort();
 }
};
struct ForkProbe{
 bool run=false;
 long seen=0,produced=0;
 double result=0;
} forkProbe;
