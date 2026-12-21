change('   scan(s,rng,l,l+a,rng.range(2),stop);','''   double f=BEST_F;
   scan(s,rng,l,l+a,rng.range(2),stop);
   if(BEST_F>f+1e-12){
    double t=min(stop,elapsed()+.0025);
    for(int x=l;x<r&&elapsed()<t;x+=5)slide(s,min(N-10,x),10,t);
   }''')
