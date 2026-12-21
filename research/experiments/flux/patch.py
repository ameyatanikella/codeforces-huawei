from pathlib import Path
P=Path(__file__).parent/'local.inc'
s=P.read_text().replace(' V search(',''' void project(bool reset){
  if(!over)return;
  Plan h;
  for(int k=0;k<n;k++){h.rank[a[k]]=k;h.next[a[k]]=n;}
  h.next[n]=n;
  V v=decode(h,30,0,0,0);
  if(!v.empty()){
   double y=objective(v);
   if(y>highScore){best=v;highScore=y;offer(v);}
   if(reset)init(v);
  }
 }
 V search(''')
s=s.replace('   if(!strict&&over&&!best.empty())init(best);','   if(!strict&&over){project(true);if(over&&!best.empty())init(best);}')
s=s.replace('if(stagnation>stale&&!best.empty()){init(best);stagnation=0;}', '''if(over&&checks%20==19)project(false);
   if(stagnation>stale&&!best.empty()){init(best);stagnation=0;}''')
s=s.replace('  return best.empty()?p:best;','  project(false);return best.empty()?p:best;')
s=s.replace('double cap=realvar("CAP",.15);','double cap=realvar("CAP",.15),ramp=realvar("RAMP",1);')
s=s.replace('action.value=-cap;', 'double base=-cap*(1.-ramp*f*.95);action.value=base;').replace('if(action.value>-cap)','if(action.value>base)')
P.write_text(s)
