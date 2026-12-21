exec(open("hist.py").read())
add(' int generation=0,tab[H]', ''' double temp=0,heat0=atof(envs("HEAT",".06")),heat1=atof(envs("COLD",".008")),pivot=atof(envs("PIVOT",".65")),costCap=atof(envs("RADIUS","3.5")),skip=atof(envs("PASS","0")),push=atof(envs("PUSH","0"));
 int cover=atoi(envs("STICK","0")),force=atoi(envs("KICK","0")),reset=atoi(envs("RESET","21")),burst=atoi(envs("CYCLE","1")),range=atoi(envs("BOUND","1"));
 ll shifts=0,down=0,rewind=0,returned=0;''')
rep('double high=1e-9','double high=1e-9') if 'double high=1e-9' in s else None
rep('double high=1.e-12,low=-1.;int owner=0,id0=-1;', '''double high=1.e-12,low=-1.;int owner=0,id0=-1;
  int tbest=-1,towner=0,tid=-1;
  double limit=force?-1e6:temp*(skip+shock[rng.next()&65535]);
  double reserve=(s.F()-BEST_F)/unit+costCap*temp;''')
rep('      if(cost>high)high=cost,best=k,owner=j,id0=i;', '''      if(cost>high)high=cost,best=k,owner=j,id0=i;
      if(temp&&i!=k&&cost+(range?reserve:costCap*temp)>0){
       double sc=cost+temp*shock[rng.next()&65535];
       if(sc>limit)limit=sc,tbest=k,towner=j,tid=i;
      }''')
rep('     double fit=d-ev*g+noise0[rng.next()&4095];','     double fit=d-ev*g+noise0[rng.next()&4095]+(i!=v+1?temp*push:0);')
rep('  if(best>=0){\n   int ids[M];','''  auto take=[&](int best,int owner,int id0){
   int ids[M];''')
cut('   if(!validOrder(p))abort();\n   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12)s.init(p),offerBest(s),won++;',' void apply(State&s,RNG&rng,double stop)', '''   if(!validOrder(p))abort();
   return p;
  };
  if(best>=0){
   auto p=take(best,owner,id0);
   if(fullCost(p)<=B&&scoreF(p)>s.F()+1.e-12){
    bool record=scoreF(p)>BEST_F+1.e-12;
    if(record||tbest<0||!cover){
     if(record)won++;else returned++;
     s.init(p);offerBest(s);return;
    }
   }
  }
  if(tbest>=0){
   auto p=take(tbest,towner,tid);
   if(fullCost(p)>B)return;
   if(scoreF(p)+unit*costCap*temp<(range?BEST_F:s.F()))return;
   if(scoreF(p)<s.F())down++;
   if(scoreF(p)>BEST_F+1e-12)won++;
   s.init(p);offerBest(s);shifts++;
  }
 }
''')
rep('  while(elapsed()<stop){\n   int a=min({126,N,span/2+rng.range(span)});', '''  double start=elapsed();int stale=0;
  while(elapsed()<stop){
   double f=(elapsed()-start)/(stop-start);
   double h=f*burst;
   temp=f<pivot?heat0*pow(heat1/heat0,(h-int(h))):0;
   if(!temp||(reset&&stale>=reset)){
    if(s.F()<BEST_F-1.e-12)s=BEST,rewind++;
    stale=0;
   }
   ll old=won;
   int a=min({126,N,span/2+rng.range(span)});''')
rep('   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);', '''   scan(s,rng,l,l+a,dr==2?rng.range(2):dr,stop);
   stale=won==old?stale+1:0;''')
rep('w.calls,w.visits,w.checked,w.joined,w.won','w.calls,w.shifts,w.down,w.returned,w.won')
