exec(open('base.py').read())
pre(' const double lose=2.4;', ''' const double reach=atof(envs("HIGH",".36")),onset=atof(envs("START",".43"));
 const int phase=atoi(envs("WAVE","0"));''')
rep('      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);','''      double x=clamp((u-onset)/(1-onset),0.,1.);
      double ramp=x*x;
      if(phase==1)ramp=x;
      if(phase==2)ramp=x*(1-cos(33*x))*.5;
      if(phase==3)ramp=x*(1-cos(89*x))*.5;
      if(phase==4)ramp=x<.5?0:1;
      control=clamp(control*exp(.10*(CH*.18+reach*ramp-feasibleSamples/32.0)),.04,4.0);''')
put()
