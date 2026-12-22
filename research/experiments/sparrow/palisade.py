"""Restrict the walk with a disjoint partial order for short intervals.
See the earlier Fence prototype and doi.org/10.1016/j.cor.2007.05.003.
All original arcs remain in force throughout the walk."""
from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 h=(d/'palisade.inc').read_text().replace('CONF','int mode=0;'if live else 'static constexpr int mode='+str(m)+';')
 counters=dict(DIAG='''ll armed=0,released=0,checked=0,rounds=0,stopped=0,bypassed=0;
 bool stage=false;vector<vector<int>>original,back;''',
 BEFORE='''if(mode&32768){if(stage||n)abort();stage=true;original=succ;back=pred;}''',
 BOUND='if(s.pos[a]>=s.pos[b]||n>N/2)abort();++armed;',
 VALID='''if(succ[a].empty()||pred[b].empty()||succ[a].back()!=b||pred[b].back()!=a)abort();
   ++released;
   if(!bypass){++checked;if(s.pos[a]>=s.pos[b])abort();}
   else ++bypassed;''',
 RESTORED='''if(stage){if(succ!=original||pred!=back)abort();stage=false;}''',
 COUNT='++rounds;')
 for k,v in counters.items():
  assert h.count(k)==1
  h=h.replace(k,v if live else '')
 sub('static void anneal(',h+'\nstatic void anneal(')
 sub('   double t=elapsed();\n   tick=', '   if(!(iters&8191))palisade.release(s);\n   double t=elapsed();\n   tick=')
 sub('purse.reset();closeWindows();','palisade.release(s);purse.reset();closeWindows();')
 sub('    nextMerge+=.085;','    palisade.release(s);nextMerge+=.085;')
 sub('    if(u>=1.0)closeWindows();','    if(u>=1.0){palisade.release(s);closeWindows();}')
 sub('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));\n   if(soft&&!(iters&8191))palisade.choose(s,frac);')
 sub('if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){', '''if(!m.type&&int(rng.s>>50&15)<liftR&&lift(s,m,win,coin,price,pressure,rng)){
     palisade.release(s,true);''')
 if live:
  sub(' propagateWindows();',' propagateWindows();palisade.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();',''' auto &ph=palisade;
 if(ph.n||ph.armed!=ph.released||ph.stage)abort();
 fprintf(stderr,"palisade %ld %ld %lld %lld %lld %lld\\n",iters,accepted,ph.armed,ph.checked,ph.bypassed,ph.rounds);
 purse.reset();closeWindows();''')
 assert z.count('{')==z.count('}');return z
if __name__=='__main__':save('palisade',safe(make(dunlin())))
