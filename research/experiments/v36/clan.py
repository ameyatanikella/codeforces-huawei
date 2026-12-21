add(' for(;;iters++){',inc('clan'))
rep('   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   if(!(iters&8191))tour(frac);
   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj)*(frac>=spawn&&frac<done?incT:1.));''')
cut('    const double f=.949;', '   while(!BEST.p.empty()&&elapsed()<TL*until)', '   }\n')
rep('double cutoff=.925','double cutoff=.95')
