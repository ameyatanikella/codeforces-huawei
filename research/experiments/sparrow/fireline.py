"""Event-based wakeup of near-miss proposals in Dunlin."""
from airfoil import *
def fire(z,m=None):
 live=m is None
 def add(a,c,count=1):
  nonlocal z
  assert z.count(a)==count,(a,z.count(a));z=z.replace(a,c)
 t=(d/'fireline.inc').read_text()
 if live:
  t=t.replace('DIAGNOSTIC','ll count=0,fired=0,valid=0,checked=0,pay=0,won=0;bool replay=false;')
  t=t.replace('REG','++count;').replace('TRIGGER','++fired;')
  t=t.replace('CHECK','''++valid;replay=true;
  if((mode&4096)&&!(valid&63)){
   auto route=s.p;
   rotate(route.begin()+m.a,route.begin()+m.b,route.begin()+m.c+1);
   int j=k<a?k:k-(c-a);
   if(route[j]!=h.a||route[j+c-a-1]!=h.b||route[h.side?j+c-a:j-1]!=h.slot)abort();
   ll g,e;fullGEi(route,g,e);
   if(g-s.Gi!=m.dGi||e-s.Ei!=m.dEi||fullCost(route)-s.cost!=m.dC)abort();
   ++checked;
  }''')
  add(' propagateWindows();',' propagateWindows();fireline.mode=atoi(envs("MODE","0"));')
  add('purse.reset();closeWindows();','''fprintf(stderr,"fireline %ld %ld %lld %lld %lld %lld %lld %lld\\n",iters,accepted,fireline.count,fireline.fired,fireline.valid,fireline.checked,fireline.pay,fireline.won);
 purse.reset();closeWindows();''')
  add('  extension=recovery/invT;', '  fireline.replay=false;extension=recovery/invT;')
 else:
  t=t.replace('int mode=0;',f'static constexpr int mode={m};')
  for h in ['DIAGNOSTIC','REG','TRIGGER','CHECK']:t=t.replace(h,'')
 add('static bool retried;',t+'\nstatic bool retried;')
 add('reflect+=.25;adjustAt=frac;', 'reflect+=.25;adjustAt=frac;fireline.reset();')
 add('  }else if(shortlist && (rng.s>>60)', '''  }else if(soft&&fireline.put!=fireline.pop&&
            !(iters&(fireline.mode&2?1:fireline.mode&4?31:7))&&fireline.pull(s,m)){
   // A woken request must pass all the original tests at its new location.
  }else if(shortlist && (rng.s>>60)''')
 add('   auto rescue=[&](double bump){','''   auto rescue=[&](double bump){
    if(!(fireline.mode&256)&&fraction>=.05)fireline.save(s,m,d+coin-bump,scal);''')
 add('     prevDepth=fraction>=origin?layers:0;', '''     if(fireline.mode&256)fireline.save(s,m,d+coin-bump,scal);
     prevDepth=fraction>=origin?layers:0;''')
 add('    turn(s,w,h,p);return true;', '''    turn(s,w,h,p);
    if(!(fireline.mode&512)){
     fireline.changed(s,h);
     for(int i=depth;i<=prevDepth;i++)for(int j=0;j<3;j++){
      int u=tails[i][j],v=heads[i][j];
      if((u<0?s.p.front():s.at(s.pos[u]+1))==v)fireline.touch(u,v);
     }
    }
    return true;''')
 add('   if(!m.type){turn(s,win,m,diff);}', '   if(!m.type){turn(s,win,m,diff);if(!(fireline.mode&1024))fireline.changed(s,m);}')
 if live:
  add('      tide.record(s);++accepted;', '      fireline.won+=fireline.replay;tide.record(s);++accepted;')
  add('   tide.record(s);\n  }\n  else{', '   fireline.pay+=fireline.replay;tide.record(s);\n  }\n  else{')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 save('fireline',safe(fire(dunlin())))
