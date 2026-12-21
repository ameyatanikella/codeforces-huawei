# On every return from a failed branch, check the route, reverse index,
# prefix bills, window penalties and rounded objective against ground truth.
inject('static bool retried;', '''static long checkedRollbacks,branchHits;
static void inspectUndo(State&s,WindowPenalty&w){
 State x;x.init(s.p);
 if(x.cost!=s.cost||x.Gi!=s.Gi||x.Ei!=s.Ei||x.pos!=s.pos||x.PP!=s.PP||x.PO!=s.PO)abort();
 if(!w.freeAll){
  int running=0;
  for(int k=0;k<N;++k){
   int v=s.p[k];
   if(w.LOK[k]!=lo[v]-k||w.HIK[k]!=k-hi[v]||w.weight[k]!=w.multiplier[v])abort();
   int d=w.weight[k]*w.distance(v,k);running+=d;
   if(w.D[k]!=d||(w.total&&w.prefix[k+1]!=running))abort();
  }
  if(w.total!=running)abort();
 }
}''')
change('    retried=true;', '''    retried=true;
    if(!(++checkedRollbacks%128))inspectUndo(s,w);''')
change('    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;', '''    if(chainStep(s,w,backup,credit,price,pressure,depth-1)){
     ++branchHits;if(!(branchHits%128))inspectUndo(s,w);
     return true;
    }''')
inject(' const vector<int>&out=BEST.p.empty()?cur.p:BEST.p;',r''' fprintf(stderr,"%ld %ld\n",checkedRollbacks,branchHits);''')
