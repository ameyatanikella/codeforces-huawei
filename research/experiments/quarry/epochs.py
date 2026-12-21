s=sub(s,'struct Film{','struct Film{\n'+(D/'epochs.inc').read_text())
s=sub(s,'film.sample(s,win,frac,iters);','''{
    film.sample(s,win,frac,iters);
    if(soft)film.update(s,win,frac,deadline,invDur,price,pressure);
   }''')
s=sub(s,'double target=factor*','double heatFrac=film.schedule(frac);\n    double target=factor*')
s=sub(s,'pow(decay,frac*(1+curve*(1-frac))*cooldown)','pow(decay,heatFrac*(1+curve*(1-heatFrac))*cooldown)')
s=sub(s,'pow(Tend/T0,frac)*exp(adj)','pow(Tend/T0,film.schedule(frac))*exp(adj)')
s=sub(s,' void print(){',''' void print(){
  fprintf(stderr,"epochs %.8f %d\\n",early,resets);''')
