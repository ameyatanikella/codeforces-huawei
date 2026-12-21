"""Cycle equal-length blocks without moving the rest of the path."""
from kagu import *
def cycle(z,mode=None):
 live=mode is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 src=(d/'grove.inc').read_text()
 if live:
  sub(' propagateWindows();',' propagateWindows();grove.mode=atoi(envs("MODE","0"));')
  src=src.replace(' int mode=0;', ' int mode=0; ll starts=0,attempts=0,shifts=0,cycles=0,units=0,checks=0,best=0,wins=0;')
  src=src.replace('  int h=mode&8?', '  starts++; int h=mode&8?')
  src=src.replace('    CHECK','''    attempts++;
    if((mode&32768)&&!(attempts&255)){
     vector<int> p=s.p;int fee=0,farthest=0;
     for(int u=0;u<=k+1;u++)copy_n(s.p.begin()+(u==k+1?a[0]:a[u+1]),h,p.begin()+a[u]);
     for(int t=0;t<N;t++){
      int delta=w.distance(p[t],t);
      farthest=max(farthest,delta);fee+=w.multiplier[p[t]]*delta;
     }
     ll g,e;fullGEi(p,g,e);
     if(fullCost(p)!=s.cost+m.dC||g!=s.Gi+m.dGi||e!=s.Ei+m.dEi||fee!=w.total+q.fee||ok!=(farthest<=8))abort();
     checks++;
    }''')
  src=src.replace('      COMMIT','''      shifts++;cycles+=k>0;units+=(k+2)*h;wins+=val>coin;
      if(!w.total)best+=s.F()>BEST_F;
      if((mode&32768)){
       if(s.cost>B||w.total>0&&!isfinite(s.F())||abs(scoreF(s.p)-s.F())>1.e-7||(!w.total&&!validOrder(s.p)))abort();
       for(int i=0;i<N;i++)for(int j:succ[i])if(s.pos[i]>=s.pos[j])abort();
      }''')
  sub('purse.reset();closeWindows();','''purse.reset();closeWindows();
 fprintf(stderr,"grove %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,grove.starts,grove.attempts,grove.shifts,grove.cycles,grove.units,grove.checks,grove.best,grove.wins);''')
 else:
  src=src.replace(' int mode=0;',f' static constexpr int mode={mode};').replace('    CHECK','').replace('      COMMIT','')
 sub('static void anneal(',src+'\nstatic void anneal(')
 sub('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);','''   if(soft&&(grove.mode&3)&&frac>=.08&&!(iters&(grove.mode&128?1023:grove.mode&256?16383:4095))
       &&grove.go(s,win,invT,price,pressure)){
    tide.record(s);accepted++;if(!win.total)offerBest(s);
   }
   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);''')
 return z
if __name__=='__main__':
 z=cycle(kagu());print('grove',len(z))
 if 'inspect'not in os.environ:
  p=b/'grove.cpp'
  if p.is_file():assert p.read_text()==z
  else:p.open('x').write(z)
