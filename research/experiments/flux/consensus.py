from pathlib import Path
d=Path(__file__).parent
s=(d/'global3.inc').read_text()
s=s.replace('  int want=integer','  census.setup(min(stop,sec()+.2));\n  int want=integer')
s=s.replace('   auto p=i?smithStart(dice.u()*4):fallback;\n   if(p.empty())p=fallback;\n   auto h=planOf(p);','''   Plan h;
   auto p=census.pack(i,h);
   if(p.empty()||objective(p)<-1e10){p=fallback;h=planOf(p);}
   if(getenv("LOG"))fprintf(stderr,"seed %d %.6f ",i,points(objective(p)));''')
s=s.replace('   add(u);worstTime=', '   if(getenv("LOG"))fprintf(stderr,"parent %.6f\\n",points(objective(u)));\n   add(u);worstTime=')
start=s.index('  int rounds=integer("ROUNDS"')
end=s.index('  if(x.empty())',start)
s=s[:start]+'''  census.setup(min(stop,sec()+.20));
  for(int k=0;k<12&&sec()<stop;k++){
   Plan q;
   auto p=census.pack(k,q);
   if(p.empty())continue;
   double y=objective(p);
   if(y>top)x=p,h=q,top=y;
  }
  if(getenv("LOG"))fprintf(stderr,"seed %d %.6f\\n",0,points(top));
'''+s[end:]
(d/'global4.inc').write_text(s)
s=(d/'pulse.inc').read_text().replace('  double release=','''  if(intensity>.9){
   double force=realvar("FORCE",.5);
   for(int i=0;i+1<n;i++)if(census.votes[a[i]][a[i+1]]*4>=census.seen*3&&dice.u()<force)frozen[a[i]]=a[i+1];
  }
  double release=''')
(d/'stiff.inc').write_text(s)
s=(d/'pulse.cpp').read_text().replace('pulse.inc"', 'consensus.inc"\n#include "stiff.inc"').replace('global3.inc','global4.inc')
(d/'collect.cpp').write_text(s)
v=(d/'stiff.inc').read_text()
(d/'stiff.inc').write_text(v.replace('struct Action{',(d/'consensus.inc').read_text()+'\nstruct Action{'))
(d/'collect.cpp').write_text(s.replace('#include "consensus.inc"\n',''))
