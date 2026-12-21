s=s.replace('static void anneal(', (d/'tournament.inc').read_text()+'\nstatic void anneal(')
s=s.replace(' double nextMerge=.625;', ''' double nextMerge=.625;
 static Contest tree;
 double constant=atof(envs("FLAT","0")),ratioTemp=atof(envs("BOOST","1"));
''')
s=s.replace('   if(soft&&dual.mode','''   if(soft&&!(iters&(tree.steps-1)))tree.play(s,win,price,pressure,frac);
   if(soft&&dual.mode''')
s=s.replace('invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','invT=1.0/(ratioTemp*T0*pow(Tend/T0,frac)*exp(adj));')
s=s.replace('carry>=0?carry:coins[rng.next()&4095]/invT;', 'carry>=0?carry:(constant?constant:coins[rng.next()&4095])/invT;')
s=s.replace(' closeWindows();\n offerBest(s);',' fprintf(stderr,"passes %d turn %d changed %d\\n",tree.num,tree.turnover,tree.choices);\n closeWindows();\n offerBest(s);')
