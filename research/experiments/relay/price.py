from pathlib import Path
d=Path('research/experiments/relay')
s=(d/'phase6.cpp').read_text().replace(' while(true){\n  double f=(elapsed()-start)/span;', ''' double wave=knob("WAVE",0),quench=knob("QUENCH",0),period=knob("PERIOD",.083),nextPhase=.14,offset=0;
 while(true){
  double f=(elapsed()-start)/span;
  if(f>=nextPhase){
   nextPhase+=period;offset=f>.83?0:wave*(offset>0?-.33:1.);
  }''').replace('price=mu*(1+bias*max(0.,1-f/.74));', '''price=mu*(1+offset+bias*max(0.,1-f/.74));
  if(quench>0&&f>1-quench)temperature*=max(.13,(1-f)/quench);''')
s=s.replace('  if(!shift){menu.update(++idx);if(idx==n)idx=0;}','  if(!shift){menu.update(++idx);if(idx==n)idx=0;}')
(d/'phase7.cpp').write_text(s)
Path('research/sources/former_names/solver_relay.cpp').write_text(s)
