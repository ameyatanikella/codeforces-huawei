exec(open('b5.py').read().rsplit('put("lab.cpp")',1)[0])
pre(' const int liftR=5;', ''' const double shape=atof(envs("SH","1")),roll=atof(envs("ROLL","1")),amp=atof(envs("AMP","0"));
 double phaseT=0;''')
rep('for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);','for(int i=0;i<4096;i++)coins[i]=pow(-log((i+.5)/4096.),shape);')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   if(!(iters&8191))phaseT=amp*max(0.,1.-pow(frac,5))*sin(iters*roll*.000005);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj+phaseT));''')
put("lab.cpp")
