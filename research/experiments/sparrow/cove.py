"""Two separate interventions on window penalties. Keep hard constraints
and best legal order unchanged. Rebuild charges on each price change."""
from kagu import *
def charge(z,mode=None):
 live=mode is None
 def sub(a,r):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,r)
 src=(d/'cove.inc').read_text()
 if live:
  src=src.replace(' long long checks=0;', ' long long checks=0;double ticks[8]{},balanced[8]{},spill[8]{},excess[8]{},traced[8]{};')
  sub('     if(iters&&(iters&8191)==0){','''     if(iters&&(iters&8191)==0){
      int bin=min(7,int(8*frac));
      cove.ticks[bin]++;
      cove.balanced[bin]+=feasibleSamples/32.;
      cove.spill[bin]+=win.total;
      cove.excess[bin]+=control*cove.price;
      cove.traced[bin]+=s.F();''')
  sub('   if(soft&&frac>=adjustAt){','   if(soft&&!(iters&2047))cove.check(s,win);\n   if(soft&&frac>=adjustAt){')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"cove %ld %ld %d %.5f %.6f %.5f %lld\\n",iters,accepted,cove.life,cove.leak,cove.ready,cove.price,cove.checks);
 for(int i=0;i<8;i++)fprintf(stderr,"slot%d %.0f %.6f %.6f %.6f %.8f\\n",i,cove.ticks[i],cove.balanced[i],cove.spill[i],cove.excess[i],cove.traced[i]);purse.reset();closeWindows();''')
  sub(' propagateWindows();',' propagateWindows();cove.mode=atoi(envs("MODE","0"));')
 else:
  src=src[:src.index(' void check(')]+'} cove;\n'
  src=src.replace(' int mode=0;',f' static constexpr int mode={mode};').replace(' long long checks=0;','')
  src=src.replace('hits=0,','').replace('hits+=z&&late[u]>.25;','')
  if not mode&64:src=src[:src.index('  double step=gain;')]+' }\n} cove;\n'
  if mode&32:src=src[:src.index('  if(!(mode&32)){')]+src[src.index('  double step=gain;'):]
  else:
   src='\n'.join(l for l in src.splitlines() if ('mode&128)' not in l or mode&128) and ('mode&256)' not in l or mode&256) and ('mode&512)' not in l or mode&512))
 sub('static inline bool quick(',src+'\nstatic inline bool quick(')
 old='''      feasibleSamples=0;
      if(!win.freeAll&&(iters&65535)==0)win.adjust(s);'''
 fresh='      cove.update(win,s,frac,feasibleSamples/32.);\n      feasibleSamples=0;'
 if live or mode&32:fresh+='\n      if((cove.mode&(32|8192))&&!win.freeAll&&(iters&65535)==0)win.adjust(s);'
 sub(old,fresh)
 if live or mode&64:sub('pressure=scale*.075*.25*control*','pressure=cove.price*scale*.075*.25*control*')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for mode in [None,0,64,32|64|1024,65,16,512]:
  z=charge(kagu(),mode)
  print('cove',mode,len(z))
  if mode is None and 'inspect'not in os.environ:(b/'cove.cpp').write_text(z)
