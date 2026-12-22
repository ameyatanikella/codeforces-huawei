 ll open=0,close=0,score=0,undo0=0,verified=0;
 void test(const State&s,const WindowPenalty&w){
  if(!(mode&32768))return;
  ++verified;State q;q.init(s.p);
  if(q.PP!=s.PP||q.PO!=s.PO||q.pos!=s.pos||q.Gi!=s.Gi||q.Ei!=s.Ei||q.cost!=s.cost||s.cost>B)abort();
  int d=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];
   if(s.pos[u]!=i||w.distance(u,i)>8)abort();
   for(int v:succ[u])if(i>=s.pos[v])abort();
   if(!w.freeAll){
    int z=w.distance(u,i)*w.multiplier[u];d+=z;
    if(z!=w.D[i]||(w.total&&w.prefix[i+1]!=d))abort();
   }
  }
  if(w.total!=d)abort();
 }
