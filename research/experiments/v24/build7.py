exec(open('build5.py').read().rsplit("put('lab.cpp')",1)[0])
exec(open('trim.py').read())
s=s.replace('REC","1','REC","0').replace('X","2.3','X","2.8').replace('BR","14','BR","16')
pre(' const int liftR=', ''' double fraction=0;
 const double ramp=atof(envs("RAMP","2")),gratis=atof(envs("CREDIT","0")),pivot=atof(envs("WHEN",".15"));
 const int join=atoi(envs("JOIN","0"));''')
rep('   double frac=(t-start)*invDur;', '   double frac=(t-start)*invDur;fraction=frac;')
cut('   if(d+coin+pressure*old<=0){','   auto reject=[&](int x){','''   auto rescue=[&](double bump){
    if(!m.type&&fraction>pivot&&int(rng.s>>43&15)<branch&&d+coin*(lose+fraction*fraction*ramp)+slack*scale>bump){
     if(pairStep(s,win,m,d+coin*(1+back),price,pressure,rng)){
      ++accepted;if(!win.total)offerBest(s);
     }
    }
   };
   if(d+coin+pressure*old<=0){rescue(0);continue;}
''')
rep('   if(diff==WindowPenalty::forbidden||reject(diff))continue;', '''   if(diff==WindowPenalty::forbidden||reject(diff)){
    if(join&&diff!=WindowPenalty::forbidden)rescue(pressure*diff);
    continue;
   }''')
rep('    if(!m.type&&fraction>pivot&&int(rng.s>>43&15)<branch&&d+coin*(lose+fraction*fraction*ramp)+slack*scale>bump){','''    if(m.type||fraction<pivot||int(rng.s>>43&15)>=branch)return;
    double grant=coin*(lose+fraction*fraction*ramp)+slack*scale;
    if(gratis>0&&d+grant<=bump&&d+grant+gratis*scale>bump){
     auto loss=[&](int i,int j){
      if(i<0||j<0)return 0.;
      return max(0.,res[i]+bid[j]-sv(i,j)*s.invQG+.002*rv(i,j));
     };
     grant+=gratis*min(scale,max({loss(s.at(m.a-1),s.p[m.b]),loss(s.p[m.c],s.p[m.a]),loss(s.p[m.b-1],s.at(m.c+1))}));
    }
    if(d+grant>bump){''')
put('lab.cpp')
