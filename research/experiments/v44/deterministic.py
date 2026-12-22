"""Deterministic proposal budgets for algorithm checks. Always benchmark real builds separately."""
from profile import b,base
from pathlib import Path
from hashlib import sha256
import sys
def control():
 t=Path('research/sources/former_names/solver_v36d.cpp').read_text()
 assert sha256(t.encode()).hexdigest()=='0c065bd478d8da04511645666fa23359eb93c29f8b98739abc60022727194e54'
 return t
def fixed(s):
 # Long time limits are used as safety stops. No score comparison counts
 # a run unless all sampling phases were assigned a fixed work allowance.
 s=s.replace(' const double TL=atof(envs("ROUTE_TL","4.75"));',' const double TL=60;')
 a='   if(t>deadline)break;\n   double frac=(t-start)*invDur;fraction=frac;'
 assert s.count(a)==1
 s=s.replace(a,'''   if(t>deadline)exit(9);
   static long steps=atol(envs("ROUTE_STEPS","1572864"));
   if(iters>=steps)break;
   double frac=double(iters)/steps;fraction=frac;''')
 s=s.replace(' double start=elapsed(),invDur=1.0/max(1e-9,deadline-start);','')
 a='  while(elapsed()<stop){'
 assert s.count(a)==1
 s=s.replace(a,'''  int probes=atoi(envs("ROUTE_BEAMS","5"));
  for(int sweep=0;sweep<probes;sweep++){
   if(elapsed()>=stop)exit(8);''')
 s=s.replace('   if(!(k&3)&&elapsed()>stop)break;', '   if(!(k&3)&&elapsed()>stop)exit(7);')
 s=s.replace('    budgetPhase(attempt,rng,min(TL*0.96,elapsed()+TL*0.065));','    exit(6);')
 assert 'ROUTE_STEPS' in s and 'ROUTE_BEAMS' in s and ' const double TL=60;' in s
 return s
def write(arm):
 if arm=='v36d':t=control()
 elif arm=='v38_original':t=base()
 else:t=(b/(arm+'.cpp')).read_text()
 s=fixed(t)
 (b/('fixed_'+arm+'.cpp')).write_text(s)
if __name__=='__main__':
 for arm in sys.argv[1:]:write(arm)
