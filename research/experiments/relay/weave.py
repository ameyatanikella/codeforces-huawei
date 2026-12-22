from pathlib import Path
d=Path('research/experiments/relay')
s=Path('versions/compact/relay.cpp').read_text().replace(' bool reposition(){',(d/'weave.inc').read_text()+' bool reposition(){')
s=s.replace(' int jumpsEvery=knob',''' cadence=knob("CADENCE",2048);spanCap=clamp(int(knob("SPANMAX",96)),12,500);perturb=knob("PERTURB",.45);
 int jumpsEvery=knob''')
s=s.replace('  library.push(f);','''  if(cadence&&f>.16&&!(iterations&(cadence-1))&&weave()){pass++;route.record();}
  library.push(f);''')
s=s.replace(' if(trace)fprintf(stderr,"projects',' if(trace)fprintf(stderr,"merges %d accepted %d large %d ",merged,accepted,large);\n if(trace)fprintf(stderr,"projects')
Path('research/sources/former_names/solver_weave.cpp').write_text(s)
