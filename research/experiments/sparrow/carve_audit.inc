 void audit(const State&s){
  int perm[K];iota(perm,perm+m,0);
  double exact=0;
  do{
   auto p=build(s,perm);++tested;
   if(validOrder(p)&&fullCost(p)<=B)exact=max(exact,scoreF(p)-s.F());
  }while(next_permutation(perm,perm+m));
  if(abs(exact-best)>1e-10||nodes>limit){
   fprintf(stderr,"mismatch %d %.12g %.12g %d\n",m,exact,best,nodes);abort();
  }
  if(best>1.e-12){
   auto p=build(s,choice);
   if(!validOrder(p)||fullCost(p)>B||abs(scoreF(p)-s.F()-best)>1.e-10)abort();
  }
  ++audited;
 }
