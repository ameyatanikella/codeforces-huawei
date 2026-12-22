from pathlib import Path
d=Path('research/experiments/relay')
s=(d/'phase7.cpp').read_text().replace(' void checkpoint(double stop', (d/'project.inc').read_text()+' void checkpoint(double stop')
s=s.replace(' int cross=knob',' int how=knob("PROJ",2),gap=knob("EVERY",65536);\n int cross=knob')
s=s.replace('   if(route.debt)route.init(answer);','''   if(route.debt){
    if(how){library.project(false,false);library.project(true,false);}
    route.init(answer);
   }''')
s=s.replace('  library.push(f);','''  if(how&&f>.4&&route.debt&&!(iterations&(gap-1)))library.project((iterations/gap)&1,how==2);
  library.push(f);''')
s=s.replace(' if(trace)fprintf(stderr,"swaps ', ' if(trace)fprintf(stderr,"projects %d legal %d ",library.projects,library.legalized);\n if(trace)fprintf(stderr,"swaps ')
s=s.replace('"WALK",.835','"WALK",.88')
(d/'phase8.cpp').write_text(s)
Path('research/sources/former_names/solver_relay.cpp').write_text(s)
