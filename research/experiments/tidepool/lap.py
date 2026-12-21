from build import *
def put(s,piece):
 s=replace(s,'struct Drift{',piece+'\nstruct Drift{')
 s=replace(s,'   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))','''   if(soft&&frac>=net.start&&lap(s,win,pivotRng,invT,price,pressure))++accepted;
   if(soft&&frac>=archStart&&!(iters&(archEvery-1)))''')
 return s
def check(s):
 s=replace(s,'static bool lap(','static int recs,hits,attempts;\nstatic bool lap(')
 s=replace(s,' if(!recent.count)return false;',' ++attempts;if(!recent.count)return false;')
 s=replace(s,'  w.update(s,m,diff);if(!w.total)offerBest(s);\n  return true;',r'''  w.update(s,m,diff);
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
piece=(d/'lap.inc').read_text()
save('lapwing',put(base,piece))
save('lapcheck',check(put(base,piece)))
# A complementary donor is the best legal route so far. Its position
# table gives the next cut without any extra preparation.
def better(piece):
 piece=replace(piece,'if(!recent.count)return false;', 'if(BEST.p.empty())return false;')
 piece=replace(piece,'int t=r.range(recent.count),u=r.range(N);','int u=r.range(N);')
 piece=replace(piece,'z=recent.next[s.p[a-1]][t]','z=BEST.at(BEST.pos[s.p[a-1]]+1)')
 return piece
save('petrel',put(base,better(piece)))
