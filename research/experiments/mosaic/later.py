s=s.replace('static void anneal(','''
struct Lagged{
 struct Record{
  double q,charge;int violations;
  double apply(double price,double fee) const{return q-price*charge-fee*violations;}
 } records[4096];
 int length=clamp(atoi(envs("HISTORY","64")),1,4096),seen=0,mode=atoi(envs("FIFO","0"));
 double trust=atof(envs("TRUST",".55")),cap=atof(envs("CAP","4")),floor=atof(envs("FLOOR",".33"));
 double lag=0.,current=0.,ceiling=0.;
 RNG pick{90423};
 void sample(const State&s,const WindowPenalty&w,double price,double fee,double base){
  Record r={logq(s.G)-.002*s.E,s.cost*INV_B,w.total};
  int slot=seen%length;
  int past=(mode||!seen)?slot:pick.range(min(seen,length));
  current=r.apply(price,fee);
  lag=seen>=length?current-records[past].apply(price,fee):0.;
  records[slot]=r;
  ++seen;
  ceiling=clamp(base*floor+trust*lag,0.,base*cap);
 }
};
static void explore(''')
s=s.replace('   anneal(cur,rng,','   explore(cur,rng,')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 Lagged history;
 double luck=atof(envs("WIDTH","1.8"));
 for(int i=0;i<4096;i++)coins[i]=max(0.,1.+luck*((i+.5)/4096.-.5));
 double limit=scale*.22;
''')
s=s.replace('double invT=1.0/T0,adj=0.0;', 'double invT=1.0/T0,adj=0.0;')
s=s.replace('adj=clamp(adj+step,-1.8,1.0);','adj=clamp(adj+step*2,-5.,2.);')
s=s.replace('invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''limit=scale*.22*exp(adj);
   invT=1.0/limit;''')
s=s.replace('  extension=recovery/invT;', '''  if(!(iters&15))history.sample(s,win,price,pressure,limit);
  double allowed=history.ceiling;
  extension=recovery*limit;''')
s=s.replace('if(shortlist&&iters%GRate==0){','if(false){')
s=s.replace('if(!fan(s,rng,m,invT,price,pressure*min(10,win.total),carry))continue;', 'if(!fan(s,rng,m,1./(allowed+1e-15),price,pressure*min(10,win.total),carry))continue;')
s=s.replace('coins[rng.next()&4095]/invT','coins[rng.next()&4095]*allowed')
s=s.replace(' closeWindows();\n offerBest(s);',' fprintf(stderr,"moves %ld steps %ld final %.3f\\n",accepted,iters,limit/scale);\n closeWindows();\n offerBest(s);')
s=s.replace(' if(soft&&dual.mode',' if(false&&soft&&dual.mode')
