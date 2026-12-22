from pathlib import Path
s=Path('research/sources/former_names/solver_v38_original.cpp').read_text()
s=s.replace('static void anneal(',Path('research/experiments/v75/sampler.inc').read_text()+'\nstatic void anneal(')
s=s.replace('   if(soft&&dual.mode', '''   static int interval=atoi(envs("EVERY","2048"));
   if(soft&&frac>=.1&&frac<.976&&!(iters&(interval-1)))sampleAssignment(s,win,pivotRng,price,pressure,1./invT);
   if(soft&&dual.mode''')
Path('research/sources/former_names/solver_v75.cpp').write_text(s)
