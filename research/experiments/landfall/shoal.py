from build import *
def tide(s):
 s=replace(s,'static bool lift(State&s,const Move&m,WindowPenalty&w,double coin,double price,double pressure,RNG&r){','static bool lift(State&s,const Move&m,WindowPenalty&w,double coin,double price,double pressure,RNG&r,bool barrier=false){')
 s=replace(s,'bool spread=extendC&&','bool spread=!barrier&&extendC&&')
 s=replace(s,'  if(!force&&spread&&k==prev){','''  // Leave a job behind if the shifted position would cross its
  // window. Keep all its descendants there too. Scan from the far
  // end for the inverse move so ancestors stay in front.
  if(barrier&&!force&&(right?a+f<lo[x]:c-f-1>hi[x])){
   force=true;add(x);
  }
  if(!force&&spread&&k==prev){''')
 return s
def shoal(s):
 s=tide(s)
 s=replace(s,'     rescue(pressure*(pay-old));','''     if(lift(s,m,win,coin,price,pressure,rng,true)){
      ++accepted;if(!win.total)offerBest(s);
     }else rescue(pressure*(pay-old));''')
 return s
save('shoal',shoal(Path('research/sources/former_names/solver_eddy.cpp').read_text()))
