"""Let the chain-failure rate determine how fast the annealing phases advance."""
from lab import *
def pace(z,m=None):
 live=m is None
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 pre='''struct PhaseProgress{
 TAG
 int probes=0,misses=0;
 double frozen=0,last=0;
 double get(double t){
  if(!mode)return t;
  if(probes>=768){
   double x=double(misses)/probes;
   frozen+=.27*(x-frozen);probes=misses=0;
  }
  double f=t;
  double amp=mode&4?.60:mode&8?1.52:1.1;
  double amount=amp*t*(1.-t);
  if(mode&1){
   // A faster transition out of initial high heat, a longer middle
   // period and an accelerated cold tail.
   f+=amount*(1-2*t);
  }else if(mode&2)f-=amount*.46;
  // If most failures are repeats, progress faster to the final phase.
  double bias=clamp((frozen-.035)*3.2,0.,1.);
  if(!(mode&16)){
   if(mode&32)f=t+(f-t)*bias;
   else if(mode&64)f=t+(f-t)*(1-bias);
   else f+=amount*(bias-.40)*(mode&128?.82:.41);
  }
  f=min(t+.24,min(.993*t+.007,max(t-.24,f)));
  if(f<last)f=last;
  return last=clamp(f,0.,1.);
 }
} pace;
'''
 sub('static bool retried;',pre.replace('TAG','int mode=0;' if live else f'static constexpr int mode={m};')+'static bool retried;')
 if live:sub(' propagateWindows();',' propagateWindows();pace.mode=atoi(envs("STUDY","0"));')
 sub(' unsigned index=memo.mark(s,m);',' ++pace.probes;unsigned index=memo.mark(s,m);')
 sub('room<=cell.room+.024*scal)return false;','room<=cell.room+.024*scal){++pace.misses;return false;}')
 sub('double frac=(t-start)*invDur;fraction=frac;', 'double frac=pace.get((t-start)*invDur);fraction=frac;')
 return z
if __name__=='__main__':
 new('pace',pace(base()));compile_all('pace')
 modes=[0,1,2,4,5,9,17,18,21,25,33,34,65,129]
 trial('pace_a','one',1,['pace:'+str(x)for x in modes],tl=2.45)
 report(['pace_a'])
