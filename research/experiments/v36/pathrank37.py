def pathrank37(record):
 add('static void rerank(const State&s,int u){','static double pathRank[505][505];')
 add('  int k=count++;\n  while(k&&key[k-1]<value){','  value+=pathRank[u][v];')
 add('static void anneal(State&s,RNG&rng,double deadline',inc('../v37/credit_paths'))
 add('   if(N>=20&&(iters&16383)==0){','   if(soft&&!(iters&16383))guidePath.priceLinks(s,win,price,pressure,frac,1./invT);')
 if record:
  add(' double edge[505][505],top;',' int runs=0,hits=0,front=0,changed=0,seen=0;double paid=0;')
  add('  solve(s,w,price,pressure);','  double t=elapsed();runs++;')
  add('   pathRank[u][v]=weight*x;', '   hits+=ratio<16;front+=x>.999999;changed+=(x>.999999&&s.pos[u]+1!=s.pos[v]);seen++;')
  rep('   pathRank[u][v]=weight*x;\n  }','   pathRank[u][v]=weight*x;\n  }\n  paid+=elapsed()-t;')
  add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ',r''' if(mainPass&&shortlist){auto &a=guidePath;fprintf(stderr,"CREDIT %d %d %d %d %d %.8f\n",a.runs,a.hits,a.front,a.changed,a.seen,a.paid);}''')
