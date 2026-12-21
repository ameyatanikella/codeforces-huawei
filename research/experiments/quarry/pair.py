s=sub(s,'struct Film{',(D/'pair.inc').read_text()+'struct Film{')
s=sub(s,'  if(shortlist&&iters%GRate==0){','''  if(shortlist&&arcs2.every&&(iters&(arcs2.every-1))==3&&arcs2.propose(s,rng,m,price,invT)){
  }else if(shortlist&&iters%GRate==0){''')
s=sub(s,' void print(){',''' void print(){
  fprintf(stderr,"pairs %d\\n",arcs2.count);''')
