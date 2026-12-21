exec(open('twins0.py').read())
exec(open('post.py').read())
add('static State stash',inc("dyad"))
add(' for(;;iters++){',''' Dyad job;
 int dyadStep=atoi(envs("RATE","64"));
 double dyon=atof(envs("DYON",".08")),dystop=atof(envs("DYOFF",".934"));''')
add('  Move m;\n  double carry=-1;', '''  if(soft&&fraction>=dyon&&fraction<dystop&&(iters& (dyadStep-1))==3){
   if(job.attempt(s,win,rng,1./invT,price,pressure)){
    ++accepted;if(!win.total)offerBest(s);
   }
   continue;
  }''')
rep(' BADN=0;\n}', ''' if(job.calls)fprintf(stderr,"DYAD %lld %lld %lld %lld %lld\\n",job.calls,job.seen,job.tries,job.good,job.wins);
 BADN=0;
}''')
analyze('''Dyad job;WindowPenalty w;w.freeAll=true;
 for(int i=0;i<N;i++)rerank(st,i),fillQ(i,12);
 while(elapsed()<t+TL)for(int ix=0;ix<32;ix++){
  if(job.attempt(st,w,rng,0.,1.,0.)){
   if(!validOrder(st.p)||fullCost(st.p)!=st.cost||abs(st.F()-scoreF(st.p))>1.e-10)abort();
   offerBest(st);
  }
 }
 printf("%lld %lld %lld %lld %lld",job.calls,job.seen,job.tries,job.good,job.wins);''')
