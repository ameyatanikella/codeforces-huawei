from pathlib import Path
d=Path('research/experiments/relay')
s=(d/'phase8.cpp').read_text().replace(' bool propose(double progress){',(d/'gap.inc').read_text()+' bool propose(double progress){')
s=s.replace('  int l=i>j?j:min(k,i),','  if(int(x>>8&15)<fan)return sample(i,j,right,k);\n  int l=i>j?j:min(k,i),')
s=s.replace(' int how=knob',''' int jumpsEvery=knob("ALLGAP",512);fan=knob("FAN",0);noise=knob("NOISE",1.);
 for(int i=0;i<16384;i++)gumbel[i]=-log(-log((i+.5)/16384.));
 int how=knob''').replace('  library.push(f);','''  if(jumpsEvery&&!(iterations&(jumpsEvery-1))&&reposition()){pass++;route.record();}
  library.push(f);''')
s=s.replace('"BRAKE",0','"BRAKE",.35').replace('if(trace)fprintf(stderr,"projects %d legal %d ",library.projects,library.legalized);','if(trace)fprintf(stderr,"projects %d legal %d jumps %d ",library.projects,library.legalized,jumps);')
(d/'phase9.cpp').write_text(s)
Path('research/sources/former_names/solver_relay.cpp').write_text(s)
