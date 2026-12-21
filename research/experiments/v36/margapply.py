add(' void scan(State&s,RNG&rng,int l,int r,bool rev,double stop){',inc('margbeam'))
rep('  int m=units;\n  Line*x=front','''  int m=units;
  Carry*b0=bins0,*b1=bins1;
  double anchor=startQuery(s,rev,l,r,m,b0[0]),top=1e-12;
  int who=-1,edge=-1,lastK=-1;
  Line*x=front''')
rep('     if(fit<floor&&n>width/2&&h!=0)continue;', '''     fit+=like[v][i]+time0[at][i];
     if(fit<floor&&n>width/2&&h!=0)continue;''')
rep('t.hash=c.code;\n   }\n   swap(x,y);','''t.hash=c.code;
'''+inc('margquery')+'   }\n   swap(x,y);swap(b0,b1);')
add('  if(best>=0){\n   int ids[M];',inc('margback'))
add(' }\n void apply(State&s,RNG&rng,double stop){', '''  if(!candidate.empty()&&fullCost(candidate)<=B&&scoreF(candidate)>s.F()+1e-12){
   advanced+=100*(exp(scoreF(candidate))-exp(s.F()))/U;
   s.init(candidate);offerBest(s);changed++;
  }''')
