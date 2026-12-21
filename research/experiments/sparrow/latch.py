"""Temporarily reverse exactly one arc at entry to a chain. Require
a legal permutation at the exit from the chain or undo every rotation."""
from kagu import *
def travel(z,mode=None):
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 src=(d/'latch.inc').read_text()
 if mode is not None:
  src=src[:src.index(' int mode=')]+f' static constexpr int mode={mode};\n int tail=-1,head=-1;RNG r{{704791537}};\n'+src[src.index(' bool start('):]
  src='\n'.join(l for l in src.splitlines() if not l.strip().startswith('++'))
 else:
  sub(' propagateWindows();',' propagateWindows();latch.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','latch.show(iters,accepted);purse.reset();closeWindows();')
 sub('static bool retried;',src+'\nstatic bool retried;')
 sub(' turn(s,w,m,v);room-=v*pressure;',''' turn(s,w,m,v);room-=v*pressure;
 bool unpaid=latch.owed(s);
 if(unpaid){
   DEEP
   if(latch.close(s,w,depth,room,price,pressure))return true;
 }'''.replace('DEEP','' if mode is not None else '''latch.deep+=depth<prevDepth;
   if((latch.mode&32768)&&!(latch.deep&127))latch.check(s,w,false);'''))
 sub('   if(gain>0){\n    if(tide.avoid(s,h,gain)', '''   bool pending=unpaid&&!latch.seals(s,L,C,D);
   if(pending){
    if(!depth)continue;
    gain-=(latch.mode&4096?.0:latch.mode&8192?.34:.14)*scal;
    SKIP
   }
   if(gain>0&&!pending){
    if(tide.avoid(s,h,gain)'''.replace('SKIP','' if mode is not None else 'latch.continued+=gain>0;'))
 sub('   auto rescue=[&](double bump){','''   auto detour=[&](bool missed){
    if(!latch.start(s,m,missed,fraction))return;
    prevDepth=latch.mode&16384?4:layers;
    BEFORE
    bool ok=chainStep(s,win,m,d+coin,price,pressure,prevDepth);
    AFTER
    latch.tail=-1;
    if(ok){
     tide.record(s);++accepted;
     if(!win.total)offerBest(s);
    }
   };
   auto rescue=[&](double bump){'''.replace('BEFORE',''if mode is not None else '''bool audit=(latch.mode&32768)&&!(latch.opened&31);
    vector<int> was;
    if(audit)was=s.p;''').replace('AFTER',''if mode is not None else '''latch.paid+=ok;
    if(audit||((latch.mode&32768)&&ok)){
     latch.check(s,win,true);
     if(!ok&&s.p!=was)abort();
    }'''))
 sub('win,pressure)&&precedenceBlock(s,m)){','''win,pressure)){
     if(!precedenceBlock(s,m)){detour(true);return;}''')
 sub('''     accepted++;if(!win.total)offerBest(s);
    }
    continue;
   }
   if(!m.type){turn''','''     accepted++;if(!win.total)offerBest(s);
    }else if(!m.type)detour(false);
    continue;
   }
   if(!m.type){turn''')
 assert z.count('{')==z.count('}')and'DEEP'not in z
 return z
if __name__=='__main__':
 for m in [None,1,2,128,2176,2304,24576]:
  z=travel(kagu(),m);print(m,len(z))
  if not os.getenv('inspect')and m is None:(b/'latch.cpp').write_text(z)
