rep(' double fraction=0;', ''' const double slow=atof(envs("SLOW","1")),rateG=atof(envs("RATE","1")),pmin=atof(envs("PMIN",".0")),pmax=atof(envs("PMAX","0"));
 const int size=atoi(envs("SIZE","16")),interval=(1<<size)-1;
 int stamp[505],arcs0[505];
 for(int i=0;i<N;i++){stamp[i]=s.pos[i];arcs0[i]=s.at(s.pos[i]+1);}
 double trend=1.,fraction=0;''')
rep('    double step=clamp(-lambda*log(.025+live*ema+(1-live)*rate/(target+1e-6)),-.06,.06);','''    // Distinguish oscillation of a few links from dispersion over the order.
    if(!(iters&interval)){
     int persistent=0;double moved=0;
     for(int i=0;i<N;i++){
      int k=s.pos[i],x=s.at(k+1);
      persistent+=x!=arcs0[i];arcs0[i]=x;
      moved+=min(1.,abs(k-stamp[i])/8.);
      stamp[i]=k;
     }
     double expected=N*(1-exp(-target*(interval+1)*.33/N));
     double motion=(.75*persistent+.25*moved)/(expected+.5);
     trend+=.48*(motion-trend);
    }
    double step=clamp(-lambda*log(.025+((1-slow)*(live*ema+(1-live)*rate/(target+1e-6))+slow*trend)/rateG),-.06,.06);''')
rep('pressure=scale*.075*.25*control*pow(2.0/.075,u*u);','''pressure=scale*.075*.25*control*pow(2.0/.075,u*u);
     pressure=max(pressure,scale*.25*(pmin+pmax*pow(u,6.)));''')
