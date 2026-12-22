   // A missing string of length z has a different feasible gap at
   // each depth. Sweep the compressed path once. Crossing a gap
   // shifts only one job from its right-hand to its left-hand slot.
   bool sweep=(policy&1)&&low<=high&&(depth||policy&2);
   if((policy&4)&&finish>=0)sweep=false;
   if((policy&8)&&depth>3)sweep=false;
   if((policy&16)&&depth<3)sweep=false;
   if((policy&32)&&!w.freeAll)sweep=false;
   if((policy&64)&&w.freeAll)sweep=false;
   if(sweep){
    ++scans;
    int z=x.n;
    auto cost=[&](int u,int j){
     int d=w.distance(u,j);
     return d>8?w.forbidden:d*w.multiplier[u];
    };
    int owed=0;
    if(!w.freeAll){
     for(int k=0;k<m;k++)owed+=cost(p[k],k+(k>=low?z:0));
    }
    int original=finish;
    for(int a=low;a<=high;a++){
     if(!w.freeAll&&a!=low)owed+=cost(p[a-1],a-1)-cost(p[a-1],a+z-1);
     if(owed>=w.forbidden||(!depth&&a==slot))continue;
     int d=owed;
     if(!w.freeAll)for(int j=0;j<z;j++)d+=cost(x.v[j],a+j);
     if(d>=w.forbidden)continue;
     Sum v=propose(a,a,Block{});
     double bound=dlogqFast(s.G,s.invQG,.001*v.g)-.000002*v.e+v.gift+coin-(v.bill-s.cost)*INV_B*price-pressure*(d-w.total);
     if(bound<=opt||tide.at-tide.full[tide.index(v.bill,s.Gi+v.g,s.Ei+v.e)]<=32)continue;
     opt=bound;finish=a;end=v;pay=d;
    }
    if(finish!=original)++rescues;
   }
