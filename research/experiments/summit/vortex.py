# Replace independent Gibbs tails by a correlated, finite-horizon
# combination of random thresholds and the stretched exponential law.
change('for(int i=0;i<4096;i++)coins[i]=-log((i+.5)/4096.);','''double shape=atof(envs("SHAPE",".72"));
 double floorLevel=atof(envs("FLOOR","0."));
 double mixLevel=atof(envs("MIX","0."));
 double mixTime=atof(envs("UNTIL",".72"));
 double baseCoin[4096];
 for(int i=0;i<4096;i++){
  double x=baseCoin[i]=-log((i+.5)/4096.);
  coins[i]=floorLevel+(1-floorLevel)*pow(x,shape);
 }
 bool flat=true;''')
inject('   if(soft&&frac>=reflect','''   if(flat&&frac>=mixTime){
    for(int i=0;i<4096;i++)coins[i]=mixLevel*coins[i]+(1.-mixLevel)*baseCoin[i];
    flat=false;
   }''')
change('const double lose=2.52;', 'const double lose=atof(envs("LIMIT","2.52"));')
change('double reflect=.45;', 'double reflect=atof(envs("FIRST",".45"));')
