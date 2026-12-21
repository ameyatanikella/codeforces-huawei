exec(open("adjusted.py").read())
add('static void anneal(State&s,RNG&rng,double deadline',inc('tidestate'))
add('  extension=recovery/invT;', '''  if(mainPass&&soft&&shortlist&&!(iters&2047)&&fraction>=swell.next&&fraction<swell.end){
   if(intervene(s,win,rng,price,pressure,invT,deadline,invDur,fraction))accepted++;
  }''')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',''' if(mainPass&&shortlist)swell.summary();''')
add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('tidal'))
add('  sort(dueOrder,dueOrder+m,','  if(pen)soften(s,l,r,rev);')
rep('  double inv=INV_B/unit;ev/=unit;eta/=unit;', '''  double inv=rate*INV_B/unit;ev/=unit;eta/=unit;
  if(pen){
   tol=coins[rng.next()&4095]*swell.drop/(tempInv*unit);high=-1.e10;
  }''')
rep('     double d=t.value+value[v][i]-C*inv;', '''     double d=t.value+value[v][i]-C*inv;
     if(pen)d+=(old0[i]-due(i,at))*penalty/unit;''')
rep('      if(cost>high)high=cost,best=k,owner=j,id0=i;', '''      if(pen&&i!=k&&cost>=-tol){
       double pick=cost+swell.mood*shock[rng.next()&65535]/(tempInv*unit)+swell.diff*min(14.,t.rank);
       ++swell.events;
       if(pick>high)high=pick,best=k,owner=j,id0=i,actual=cost;
      }
      if(!pen&&cost>high)high=cost,best=k,owner=j,id0=i;''')
rep('t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;t.last=i;t.hash=c.code;', '''t.rem.del(i);t.due.del(z.deadline);t.tm+=z.len;
    if(pen)t.rank+=(t.last==m?i!=0:i!=t.last+1);
    t.last=i;t.hash=c.code;''')
add('   if(!validOrder(p))return;\n   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)', '''   if(pen){accept(s,p);return;}''')
add('static void polish(State&s,double deadline){',inc("tide"))
