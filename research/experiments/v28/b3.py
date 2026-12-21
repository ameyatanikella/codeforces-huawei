exec(open('core.py').read())
rep(' int old=w.before(m);\n oldKey[depth]', ' int old=m.type?0:w.before(m);\n oldKey[depth]')
rep(' int v=w.delta(s,m,old,no);\n if(v==w.forbidden)return false;\n applyMove(s,m);w.update(s,m,v);room-=v*pressure;', ''' int v=0;
 if(!m.type){
  v=w.delta(s,m,old,no);
  if(v==w.forbidden)return false;
  applyMove(s,m);w.update(s,m,v);room-=v*pressure;
 }''')
rep(' int g=-1;double low=1e5;\n for(int k:cuts)', ' int g=m.a;double low=1e5;\n if(!m.type)for(int k:cuts)')
pre(' Move inv;inv.a=m.a;inv.c=m.c;inv.b=cuts[1];inv.dC=-m.dC;inv.dGi=-m.dGi;inv.dEi=-m.dEi;', ' if(m.type)return false;')
pre(' const double lose=2.4;', ''' const int starter=atoi(envs("STEP","128")),favor=atoi(envs("FAVOR","2"));
 const double allow=atof(envs("START",".5")),chill=atof(envs("HEAT",".9")),extraR=atof(envs("EX",".26"));''')
rep('  if(shortlist&&iters%GRate==0){','''  if(soft&&fraction>allow&&(iters%starter)==19){
   prevDepth=layers+1;
   int u=BADN&&rng.range(4)<favor?BADA[rng.range(BADN)]:rng.range(N);
   int g=s.pos[u]+1;
   if(g<N){
    m.type=3;m.a=g;m.c=-2;
    extension+=extraR*scal;
    if(chainStep(s,win,m,coins[rng.next()&4095]*chill/invT,price,pressure,prevDepth)){
     accepted++;if(!win.total)offerBest(s);
    }
   }
   continue;
  }
  if(shortlist&&iters%GRate==0){''')
rep('  double best=depth?-extension:0.,remain=0;', '  double best=depth?-extension:0.,remain=0;')
put("lab.cpp")
