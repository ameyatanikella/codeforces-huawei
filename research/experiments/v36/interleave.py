exec(open("rolling.py").read())
cut(' pair<int,int> select(const State&s,RNG&rng){',' int generation=0,tab[H]',inc('islands'))
# A separate mix of random ordinary windows and distributed cuts.
rep('  int n=min({N,126,span/2+rng.range(span)});','''  int n=min({N,126,span/2+rng.range(span)});
  if(rng.uni()>=chance){
   int start=rng.range(N-n+1);
   if(rng.range(5)==0)start=rng.range(2)?0:N-n;
   fill_n(brk,N,1);length+=n;objects+=n;spans++;
   return {start,start+n};
  }''')
rep('chance=set0(19,0,.68,1)','chance=atof(envs("WT",".86"))')
rep('degree=level(21,10,17,24),span=100','degree=level(21,10,17,24),span=atoi(envs("LEN","100"))')
rep('wobble=.09','wobble=atof(envs("WOB",".1"))')
