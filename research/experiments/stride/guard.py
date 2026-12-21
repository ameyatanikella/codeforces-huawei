# Cut off early search only on instances where many places are interchangeable.
inject('static void anneal(State&s,RNG&rng,double deadline,double heat=1.0,double mu0=0.0){','''static double floorStart=atof(envs("START",".09")),rise=atof(envs("RISE","0"));
static int limitTry=atoi(envs("LIM","0")),allow=atoi(envs("ALLOW","2")),ban=atoi(envs("BAN","1"));
static int lastTry[505][505];''')
change(' frac+=launch*(1-frac);',' frac+=floorStart*(1-frac);')
change('if(period&&tick-failed[a][b]<period&&((rng.s>>23)&7))return;', '''if(ban==1&&period&&tick-failed[a][b]<period&&((rng.s>>23)&7))return;
     if(ban==2&&tick-failed[a][b]<period&&tick-lastTry[s.p[m.b-1]][s.p[m.b]]<period&&((rng.s>>23)&7))return;''')
change('else if(period)failed[a][b]=tick;', '''else if(period){failed[a][b]=tick;if(ban==2)lastTry[s.p[m.b-1]][s.p[m.b]]=tick;}''')
change('if(d+grant*work>bump&&precedenceBlock(s,m)){','if(d+grant*(work+rise*(fraction-.5))>bump&&precedenceBlock(s,m)){')
change('int old=w.before(m);\n oldKey', '''int old=w.before(m);
 oldKey''')
change(' int v=w.delta(s,m,old,no);', ''' int v=w.delta(s,m,old,[&](int z){return room-z*pressure< -taxR*scal-1.4*extension;});''')
change('   if(d+coin+pressure*old<=0){rescue(0);continue;}','''   if(d+coin+pressure*old<=0){rescue(0);continue;}''')
change('if(v==w.forbidden||room-v*pressure< -taxR*scal-1.4*extension)return false;', 'if(v==w.forbidden||room-v*pressure< -taxR*scal-1.4*extension)return false;')
change(' int trials=span?nextK:0;', ''' int trials=span?nextK:0;
  if(limitTry&&depth==prevDepth)trials=min(trials,2*span);''')
change('  if(mainPass)price=1.0+extraP*initprice','  if(mainPass)price=1.0+extraP*initprice')
