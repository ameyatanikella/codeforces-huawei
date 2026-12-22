from workshop import *
def make(z,m=None):
 live=m is None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 h=(d/'caravan.inc').read_text()
 tags=dict(OPTIONS='int mode=0;long long batches=0,blocks=0,offered=0,kept=0,broken=0,checks=0;',START='batches++;auto oldOrder=s.p;',PIECES='blocks+=n;',TEST='offered++;',THAW='broken++;',VERIFY='''++kept;
     if((mode&32768)&&!(kept&7)){
      for(int i=1;i<N;i++){
       int x=oldOrder[i-1],y=oldOrder[i];
       if(first[x]==first[y]&&s.pos[x]+1!=s.pos[y])abort();
      }
      State a;a.init(s.p);int bill=0;
      if(a.cost!=s.cost||a.Gi!=s.Gi||a.Ei!=s.Ei||a.cost>B||s.pos!=a.pos||s.PO!=a.PO||s.PP!=a.PP)abort();
      for(int i=0;i<N;i++){
       int x=s.p[i];
       bill+=w.multiplier[x]*w.distance(x,i);
       for(int v:pred[x])if(s.pos[v]>=i)abort();
      }
      if(bill!=w.total)abort();++checks;
     }''')
 for a,t in tags.items():
  assert h.count(a)==1
  h=h.replace(a,t if live else f'static constexpr int mode={m};' if a=='OPTIONS'else '')
 if live:
  sub(' propagateWindows();',' propagateWindows();caravan.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''auto&cc=caravan;
 fprintf(stderr,"caravan %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,cc.batches,cc.blocks,cc.offered,cc.kept,cc.broken,cc.checks);
 purse.reset();closeWindows();''')
 a='static void anneal(State&s,RNG&rng,'
 sub(a,h+'\n'+a)
 a='   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))'
 sub(a,'''   if(soft&&caravan.mode&&recent.count>=4&&frac>.17&&frac<.946&&!(iters&(caravan.mode&2048?2047:8191)))
    accepted+=caravan.go(s,win,pivotRng,price,pressure,invT);
'''+a)
 return z
if __name__=='__main__':save('caravan',safe(make(dunlin())))
