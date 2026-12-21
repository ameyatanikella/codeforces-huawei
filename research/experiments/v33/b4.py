exec(open('b3.py').read().rsplit('put()',1)[0])
pre('// Move a block across a specific early/late job.', '') if False else None
pre('static bool slide(const State&s,const WindowPenalty&w,RNG&r,Move&m,double T,double price,double pressure,int span,int tries,double fuzz){','static double betaS,slopeS,ctrlS;')
pre(' const double lose=2.4;', ''' betaS=atof(envs("BETA","1"));slopeS=atof(envs("SLOPE","1"));ctrlS=atof(envs("WAVE","0"));''')
rep('  if(merit>best)best=merit,src=a;', '''  int k=plus?at:at+1;
  ll cost=(s.PP[b]-s.PP[a])*(s.PO[k]-s.PO[a])-(s.PO[b]-s.PO[a])*(s.PP[k]-s.PP[a]);
  merit-=betaS*cost*price*INV_B;
  if(merit>best)best=merit,src=a;''')
rep('  double f=val(l,U)+val(V,u)-val(l,u)-P*s.PO[k]+Q*s.PP[k]-diff*pressure+T*fuzz*shock[(off+k)&65535];','  double f=val(l,U)+val(V,u)-val(l,u)-slopeS*(P*s.PO[k]-Q*s.PP[k])-diff*pressure+T*fuzz*shock[(off+k)&65535];')
rep('      control=clamp(control*exp(.10*(CH*.18-feasibleSamples/32.0)),.04,4.0);','''      double x=max(0.,(u-.32)/.68);
      control=clamp(control*exp(.10*(CH*.18+ctrlS*x*(1-cos(33*x))*.5-feasibleSamples/32.0)),.04,4.0);''')
put()
