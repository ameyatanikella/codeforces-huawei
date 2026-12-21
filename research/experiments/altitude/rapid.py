# A new policy controls how much effort goes into the immediate repair
# vs looking for another pair with very strong edge prices.
sub(' double nextMerge=.625;', ''' double nextMerge=.625;
 const int stepMax=atoi(envs("STEP","4")),delta=atoi(envs("ROW","2"));
 const double worth=atof(envs("WORTH","1")),phase=atof(envs("PHASE",".5"));
 const int prepass=atoi(envs("EARLY","2")),slack0=atoi(envs("AFTER","2"));
 const double hit=atof(envs("HIT","1"));''')
sub('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   stepK=invK=frac<phase?prepass:stepMax;
   nextK=stepK*(frac<phase?slack0:delta)*2;
   extension=recovery/invT;''')
sub('    double grant=coin*(lose+fraction*fraction*ramp);','''    double grant=coin*(lose+fraction*fraction*ramp)*(fraction<phase?hit:worth);''')
sub(' BADN=0;\n}', ''' fprintf(stderr,"cycles %ld %ld\\n",iters,accepted);
 BADN=0;
}''')
