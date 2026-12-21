exec(open('b4.py').read().rsplit('put("lab.cpp")',1)[0])
rep('   if(i<N&&hole(s,win,i,coins[rng.next()&4095]/invT,price)){','   if(i<N&&hole(s,win,i,coins[rng.next()&4095]*heatH/invT,price)){')
pre(' const double lose=2.4;', ''' const double heatH=atof(envs("HEAT",".6")),ignore=atof(envs("SKIP",".5"));
 const int branch=atoi(envs("BR","0"));''')
rep('      ++accepted;if(!win.total)offerBest(s);\n     }','''      ++accepted;if(!win.total)offerBest(s);
     }else if(fraction>=ignore&&int((rng.s>>18)&127)<branch){
      int i=rng.s&16384?(rng.s&32768?m.a:m.c):(rng.s&32768?m.b:m.b-1);
      if(hole(s,win,i,coin*heatH,price)){
       ++accepted;if(!win.total)offerBest(s);
      }
     }''')
put("lab.cpp")
