sub('static void anneal(',(d/'exchange.inc').read_text()+'\nstatic void anneal(')
sub(' double nextMerge=.625;', ''' double nextMerge=.625;
 exchange0.config();int xf=atoi(envs("XF","255"));''')
sub('   if(soft&&dual.mode', '''   if(soft&&frac>.08&&!(iters&xf))for(int attempt=0;attempt<exchange0.tries;attempt++){
    if(exchange0.propose(s,win,pivotRng,invT,price,pressure)){++accepted;if(!win.total)offerBest(s);}
   }
   if(soft&&dual.mode''')
sub(' BADN=0;\n}', ''' fprintf(stderr,"cycles %ld %ld %ld\\n",exchange0.loops,exchange0.closed,exchange0.wins);
 BADN=0;
}''')
