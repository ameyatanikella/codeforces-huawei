exec(open("adjusted.py").read())
add('static inline bool quick(const State&s,RNG&rng,Move&m){',inc('gateway'))
add('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist&&!(iters&(gateway.period-1)))gateway.update(s,frac);')
rep(' if(int((r>>47)&7)<oldP&&recent.count>=4){',''' int stamp=0;
 if(int(r>>47&7)<gateway.sub&&(stamp=gateway.seek(s,u,r))){
  e=v=stamp&511;
 }else if(int((r>>47)&7)<oldP&&recent.count>=4){''')
add(' {\n  if(side?(x+int(left)<lo[v]-8',''' if(stamp){
  if(gateway.detail&1)side=stamp&512;
  if(gateway.detail&2)gap=stamp>>10;
 }''')
rep(' if(int(a>>46&7)<oldP&&recent.count>=4){',''' int stamp=0;
 if(int(a>>46&7)<gateway.sub&&(stamp=gateway.seek(s,u,a))){
  e=v=stamp&511;
 }else if(int(a>>46&7)<oldP&&recent.count>=4){''')
add(' if(side?WindowPenalty::distance(v,i-(i>j))>8:',' if(stamp&&(gateway.detail&1))side=stamp&512;')
add(' int mn=i<j?(side?j+1:0):j+1,mx=i<j?', ' if(stamp&&(gateway.detail&2))gap=stamp>>10;')
add(' if(mainPass&&shortlist)fprintf(stderr,"LOOP ', ''' if(mainPass&&shortlist)fprintf(stderr,"GATE %d %lld %lld %lld\\n",gateway.epoch,gateway.events,gateway.tries,gateway.served);''')
