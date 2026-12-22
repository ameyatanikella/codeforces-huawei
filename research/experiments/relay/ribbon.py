from pathlib import Path
d=Path('research/experiments/relay')
s=Path('versions/compact/relay.cpp').read_text().replace(' bool reposition(){',(d/'ribbon.inc').read_text()+' bool reposition(){')
s=s.replace(' int jumpsEvery=knob',''' periods=knob("PERIODS",4096);links=clamp(int(knob("LINKS",3)),2,4);reach=clamp(int(knob("REACH",12)),4,15);
 int jumpsEvery=knob''')
s=s.replace('  library.push(f);','''  if(periods&&f>.23&&!(iterations&(periods-1))&&ribbon()){pass++;route.record();}
  library.push(f);''')
s=s.replace(' if(trace)fprintf(stderr,"projects',' if(trace)fprintf(stderr,"matches %d complex %d ",chains,complex);\n if(trace)fprintf(stderr,"projects')
Path('research/sources/former_names/solver_ribbon.cpp').write_text(s)
