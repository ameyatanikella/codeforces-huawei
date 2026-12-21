"""Replace a failed rotation with a compound move. If a third step is
needed the existing chain code starts with the debt-clearing rotation.
No invalid order reaches the acceptance or best-route logic."""
from kagu import *
def bypass(z,fixed=None):
 live=fixed==None
 def sub(a,t):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,t)
 q=(d/'barrier.inc').read_text()
 if not live:
  q=q[:q.index(' int mode=0;')]+f' static constexpr int mode={fixed};\n'+q[q.index(' RNG dice'):]
  q='\n'.join(l for l in q.splitlines()if not l.lstrip().startswith('++'))
  if not fixed&128:q=q[:q.index('  if(mode&128)')]+q[q.index('  if(best>0)'):]
  if not fixed&4:q=q[:q.index('  if(pick.b')]+q[q.index('  Move inv;'):]
  assert 'show(' not in q and '++opened' not in q
 else:
  sub(' propagateWindows();',' propagateWindows();barrier.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','barrier.show(iters);purse.reset();closeWindows();')
 sub('static void anneal(',q+'\nstatic void anneal(')
 event='''   auto doubleMove=[&](bool missed){
    BEFORE
    bool ok=barrier.build(s,win,m,d+coin,price,pressure,fraction,missed);
    if(ok){
     ++accepted;tide.record(s);
     if(!win.total)offerBest(s);
    }
    AFTER
   };
'''
 event=event.replace('BEFORE','''bool inspect=(barrier.mode&4096)&&(!(barrier.asked&127));
    vector<int> before;if(inspect)before=s.p;
    double saved=BEST_F;'''if live else'')
 event=event.replace('AFTER','''barrier.high+=BEST_F>saved;
    if(inspect||((barrier.mode&4096)&&ok)){
     if(inspect&&!ok&&before!=s.p)abort();
     ll g,e;fullGEi(s.p,g,e);int delta=0;
     if(g!=s.Gi||e!=s.Ei||s.cost!=fullCost(s.p)||s.cost>B)abort();
     for(int i=0;i<N;i++){
      int u=s.p[i];if(s.pos[u]!=i)abort();
      if(s.PO[i]+O[u]!=s.PO[i+1]||s.PP[i]+PIN[u]!=s.PP[i+1])abort();
      for(int v:succ[u])if(s.pos[v]<=i)abort();
      delta+=win.multiplier[u]*win.distance(u,i);
      if(win.total&&win.prefix[i+1]!=delta)abort();
     }
     if(delta!=win.total)abort();
     barrier.audits++;
    }'''if live else'')
 sub('   auto rescue=[&](double bump){',event+'   auto rescue=[&](double bump){')
 sub('win,pressure)&&precedenceBlock(s,m)){','''win,pressure)){
     if(!precedenceBlock(s,m)){doubleMove(true);return;}''')
 sub('''     accepted++;if(!win.total)offerBest(s);
    }
    continue;
   }
   if(!m.type){turn''','''     accepted++;if(!win.total)offerBest(s);
    }else if(!m.type)doubleMove(false);
    continue;
   }
   if(!m.type){turn''')
 assert z.count('{')==z.count('}')and'BEFORE'not in z
 return z
if __name__=='__main__':
 for m in [None,0,1,2,4,128,256,269,396]:
  z=bypass(kagu(),m)
  print('barrier',m,len(z))
  if not os.getenv('inspect') and m is None:(b/'barrier.cpp').write_text(z)
