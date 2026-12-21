from build import *
# The multi-pass downloads reset to a seed. Carry the actual best complete
# path instead. It is already in the current orientation. Keep both dual
# prices and every sampled prefix for the final pass.
def relay(s,cool):
 s=replace(s,' int size=3840;', ' int size=3840,rate=3840;')
 s=replace(s,'  next+=(.985-start)/size;','  next+=(.985-start)/rate;')
 s=replace(s,'    if(!net.n&&frac>=net.next){','    if(net.next==net.start&&frac>=net.next){')
 s=replace(s,'   anneal(cur,rng,TL*(N<50?.962:cutoff),.7);','''   double end=TL*cutoff;
   if(N<50||BEST.p.empty())anneal(cur,rng,TL*(N<50?.962:cutoff),.7);
   else{
    net.rate=net.size/2;
    anneal(cur,rng,(elapsed()+end)/2,.7);
    cur=BEST;
    net.next=net.start;
    flow=Flow{};drift=Drift{};memory0=Survival{};
    memset(dead,0,sizeof(dead));
    makeCandidates();
    anneal(cur,rng,end,.7);
   }''')
 if cool:
  s=replace(s,' double invT=1.0/T0,adj=0.0;', ''' if(net.n)T0=sqrt(T0*Tend);
 double invT=1.0/T0,adj=0.0;''')
 return s
save('undertow',relay(base,True))
save('catamaran',relay(base,False))
