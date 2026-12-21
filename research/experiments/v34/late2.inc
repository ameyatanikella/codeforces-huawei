   if(soft){
    Stamp here{logq(s.G)-.002*s.E,s.cost*INV_B,win.total};
    if(saved>=lag&&frac>=onset){
     auto&prev=ring[(saved-lag)&511];
     double delta=here.ge-prev.ge-price*(here.c-prev.c)-pressure*(here.w-prev.w);
     share=part;allowance=part*clamp(delta,0.,ceilingM/invT);
    }
    ring[saved++&511]=here;
   }
