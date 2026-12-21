change('flip(s);flip(BEST);w.init(s);','''flip(s);flip(BEST);w.init(s);
 auto verify=[&](const State&x){
  ll g,e;fullGEi(x.p,g,e);
  if(x.cost!=fullCost(x.p)||g!=x.Gi||e!=x.Ei)abort();
  for(int i=0;i<N;i++)for(int v:succ[x.p[i]])if(x.pos[v]<=i)abort();
 };
 verify(s);verify(BEST);
 if(!validOrder(BEST.p))abort();''')
change('for(int i=0;i<net.n;i++)reverse(net.p[i],net.p[i]+N);','''if(w.total!=w.prefix[N])abort();
 fputs("flip\\n",stderr);
 for(int i=0;i<net.n;i++)reverse(net.p[i],net.p[i]+N);''')
