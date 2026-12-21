from build import *
def put(s,piece):
 s=replace(s,'struct Drift{',piece+'\nstruct Drift{')
 s=replace(s,'   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))','''   if(soft&&frac>=net.start&&circuit(s,win,pivotRng,invT,price,pressure))++accepted;
   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))''')
 return s
def check(s):
 s=replace(s,'static bool circuit(','static int recs,hits,attempts;\nstatic bool circuit(')
 s=replace(s,' int u=BADN&&r.range(2)?BADA[r.range(BADN)]:r.range(N);',' ++attempts;int u=BADN&&r.range(2)?BADA[r.range(BADN)]:r.range(N);')
 s=replace(s,' w.update(s,m,m.j);if(!w.total)offerBest(s);\n return true;',r'''  w.update(s,m,m.j);
  ++hits;State q;q.init(s.p);
  int sum=0;
  for(int i=0;i<N;i++){
   int x=s.p[i];for(int z:pred[x])if(q.pos[z]>=i)abort();
   sum+=w.multiplier[x]*w.distance(x,i);
   if(w.total&&w.prefix[i+1]!=sum)abort();
  }
  if(q.pos!=s.pos||q.Gi!=s.Gi||q.Ei!=s.Ei||q.PO!=s.PO||q.PP!=s.PP||q.cost!=s.cost||sum!=w.total||q.cost>B)abort();
  if(!w.total){if(s.F()>BEST_F)++recs;offerBest(s);}
  return true;''')
 return replace(s,' fputs(buf.c_str(),stdout);',r''' fprintf(stderr,"%d %d %d\n",attempts,hits,recs);
 fputs(buf.c_str(),stdout);''')
piece=(d/'circuit.inc').read_text()
save('gannet',put(base,piece))
save('circuitcheck',check(put(base,piece)))
