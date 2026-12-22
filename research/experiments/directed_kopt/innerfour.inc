  // A failed rotation can leave a weak pair that is cheap to reconnect
  // via two crossed pairs. Carry that 4-opt into the same chain search.
  if((bridge.plan&4)&&(!more.b||(bridge.plan&8))&&(!(bridge.plan&16)||depth==prevDepth)){
   int partner=bridge.partner(s,g);
   if(partner>=0){
    ++bridge.inner;
    for(int t=0;t<(bridge.plan&32?2:4);t++){
     Move h;
     if(!bridge.pairUp(s,g,partner,t,h))continue;
     double worst=0;
     double val=room+deltaF(s,h,1,price)+bridge.credit(s,h,&worst);
     int d=w.before(h);
     if(val+pressure*d<=bound)continue;
     int p=w.delta(s,h,d,[&](int x){return val<=pressure*x+bound;});
     if(p==w.forbidden)continue;
     double gain=val-pressure*p;
     if(gain<=bound||!fourPrec(s,h))continue;
     array<ll,3> key{s.cost+h.dC,s.Gi+h.dGi,s.Ei+h.dEi};
     int i=depth;while(i<=prevDepth&&oldKey[i]!=key)i++;
     if(i<=prevDepth)continue;
     if(gain>0){
      if(tide.avoid(s,h,gain))continue;
      ++bridge.passed;
      turn(s,w,h,p);
      if(bridge.plan&65536)bridge.test(s,w);
      return true;
     }
     if(!depth)continue;
     gain+=min(ceiling,weightR*worst);
     if(gain>best){
      if(branch)backup=more,second=best,credit=remain;
      best=gain;more=h;remain=val;arg1=s.p[h.a];arg2=s.p[h.c];
      ++bridge.used;
     }else if(branch&&gain>second){
      backup=h;second=gain;credit=val;
     }
    }
   }
  }
