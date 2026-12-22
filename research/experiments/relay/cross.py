from pathlib import Path
d=Path('research/experiments/relay')
s=(d/'phase3.cpp').read_text()
s=s.replace(' bool propose(double progress){',(d/'exchange.inc').read_text()+' bool propose(double progress){')
s=s.replace(' trials=knob',' int cross=knob("X",18);exchangeK=knob("XK",4);\n trials=knob')
s=s.replace('if(propose(f))','if(((j+19)%256<cross&&n>=12)?exchange():propose(f))')
s=s.replace('if(trace)fprintf(stderr,"iters', 'if(trace)fprintf(stderr,"swaps %.0f ",swaps);\n if(trace)fprintf(stderr,"iters')
s=s.replace('  if((iterations&8191)==0){','  if((iterations&8191)==0){')
# Spread the inverse moves over batches instead of clustering them.
s=s.replace('(j+19)%256','(j*97+19)%256')
(d/'phase4.cpp').write_text(s)
Path('research/sources/former_names/solver_relay.cpp').write_text(s)
