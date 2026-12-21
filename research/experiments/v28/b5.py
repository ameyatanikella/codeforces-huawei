exec(open('core.py').read())
rep('const double cooldown=1,stopsoft=.955,CH=.12;', '''const double cooldown=atof(envs("DEC","1")),stopsoft=atof(envs("STOP",".96")),CH=.12;
 const double freeze=atof(envs("FR",".89")),rampF=atof(envs("COLD",".23")),force=atof(envs("FORCE","1.4"));''')
rep('    if(u>=1.0)closeWindows();','''    if(u>=1.0){
     if(win.total){closeWindows();win.init(s);}
     soft=true;pressure=force*scal;
    }''')
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(frac>=freeze){
    double u=(frac-freeze)/(1-freeze);
    invT/=1-u*(1-rampF);
   }''')
rep('   double cutoff=.925,until=.974;', '   double cutoff=atof(envs("END",".982")),until=.984;')
rep('    const double f=.949;', '    const double f=cutoff+min(.023,max(0.,(.98-cutoff)/2));')
rep('     prevDepth=fraction>=origin?layers:0;', '''     if(pressure>scal&&win.total==0&&d+grant<=0)return;
     prevDepth=fraction>=origin?layers:0;''')
rep(' const double grantW=1,startCredit=.63,gateW=1,radiusW=1.5;', ' const double grantW=1,startCredit=atof(envs("AT",".63")),gateW=1,radiusW=1.5;')
put("lab.cpp")
