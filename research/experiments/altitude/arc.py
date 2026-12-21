sub('static void anneal(',(d/'arc.inc').read_text()+'\nstatic void anneal(')
sub(' double nextMerge=.625;', ''' double nextMerge=.625;
 if(shortlist)market.init();int am=atoi(envs("STYLE","0"));
 double on0=atof(envs("ON",".03"));''')
sub('    if((iters&511)==0){', '''    if(frac>=on0&&!(iters&(market.refresh-1))){
     market.update(s,price);
     for(int a=0;a<N;++a)fillQ(a,shortlist);
    }
    if((iters&511)==0){''')
sub('     rerank(s,u);\n     rerank(s,(u+1)%N);', '''     if(frac<on0||am){rerank(s,u);rerank(s,(u+1)%N);}''')
