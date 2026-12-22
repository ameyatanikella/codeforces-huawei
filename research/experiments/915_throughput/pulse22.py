from pathlib import Path
s=Path('hyb3b.cpp').read_text()
# Keep the marginals computed by the accepted line search. Restore only after exhaustion.
s=s.replace('if(tr==8){if(!nh)break;', 'if(tr==8){eval(lam,gr);if(!nh)break;').replace('  eval(lam,gr);return err;', '  return err;')
# Only start a second solve when it is likely to leave room for annealing.
s=s.replace('if((pass&&top>0)||elapsed()>stop)break;', 'if((top>0&&(pass||elapsed()>.72*stop))||elapsed()>stop)break;')
# Guard against a long beam iteration
s=s.replace('double now=elapsed(),each=', 'double now=elapsed();if(now>stop*1.28)return;double each=')
s=s.replace('for(int w=pass?30000:100;', 'for(int w=pass?18000:100;')
Path('pulse22.cpp').write_text(s)
