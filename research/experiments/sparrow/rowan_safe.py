"""Keep identical screening thresholds in actual and shadow descendants.
The extra line for a competitor is recorded *before* the original
second-choice comparison, with no relaxation of the scan's early bound."""
from rowan import *
def safe_run(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x));z=z.replace(x,y)
 sub('    if(!collect)bound=max(bound,(branch?second:best)-ceiling);','    bound=max(bound,(branch?second:best)-ceiling);')
 sub('if(t.done!=ok||t.cost!=s.cost||t.gain!=s.Gi||t.loss!=s.Ei||t.debt!=w.total)abort();',r'''if(t.done!=ok||t.cost!=s.cost||t.gain!=s.Gi||t.loss!=s.Ei||t.debt!=w.total){
   fprintf(stderr,"check group=%d ok=%d,%d cost=%lld,%lld g=%lld,%lld e=%lld,%lld debt=%d,%d\n",group,t.done,int(ok),t.cost,s.cost,t.gain,s.Gi,t.loss,s.Ei,t.debt,w.total);
   abort();
  }''')
 sub('    if(v.cost>B||(p.legal&&!validOrder(v.p)))abort();',r'''    if(v.cost>B||(p.legal&&!validOrder(v.p))){
     fprintf(stderr,"invalid shadow in group %d option %d cost=%lld/%lld pen=%d\n",group,u,v.cost,B,y.total);abort();
    }''')
 # Confirm each replay reconstructs its exact cost, gain, risk, windows
 # and all precedence relations directly from the full order.
 sub('   p.won=ok;',r'''   p.won=ok;
   if(ok){
    ll gg,ee;fullGEi(v.p,gg,ee);int d=0;
    for(int k=0;k<N;k++){
     int t=v.p[k];if(v.pos[t]!=k)abort();
     d+=y.multiplier[t]*WindowPenalty::distance(t,k);
     for(int j:succ[t])if(v.pos[t]>=v.pos[j])abort();
    }
    if(d!=y.total||fullCost(v.p)!=v.cost||v.Gi!=gg||v.Ei!=ee)abort();
   }else if(v.p!=s.p||v.cost!=s.cost||v.Gi!=s.Gi||v.Ei!=s.Ei||y.total!=w.total)abort();''')
 # Mark the origin of all internal stops in the experimental area.
 start=z.index('struct QuillUndo')
 end=z.index('static constexpr int scene=',start)
 trace=z[start:end].replace('abort();',r'''do{fprintf(stderr,"Rowan invariant in line %d\n",__LINE__);abort();}while(0);''')
 return z[:start]+trace+z[end:]
if __name__=='__main__':
 z=safe_run(diagnostic(dunlin()))
 assert z.count('{')==z.count('}')and 'if(!collect)bound='not in z
 (b/'rowan_safe.cpp').write_text(z)
