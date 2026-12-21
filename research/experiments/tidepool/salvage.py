from build import *
# Reinterpret summit_v24's second candidate criterion. Price the last
# positions by the full slot bill and prefer less contested endpoints.
def two_lists(s):
 return replace(s,'''  partial_sort(row.begin(),row.begin()+count,row.end(),[&](int x,int y){
   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];
  }
  );''','''  int core=count>20&&row.size()>24?20:count;
  partial_sort(row.begin(),row.begin()+core,row.end(),[&](int x,int y){
   return weight[a][x]-alpha*bid[x]>weight[a][y]-alpha*bid[y];
  });
  if(core<count)partial_sort(row.begin()+core,row.begin()+count,row.end(),[&](int x,int y){
   auto val=[&](int v){return weight[a][v]-tax[a][v]-bid[v];};
   return val(x)>val(y);
  });''')
# summit_fast keys on gain and cost. Compare the full permutation
# instead, because two different paths can tie on both and diverge later.
def thin(s):
 return replace(s,'''  copy_n(s.p.data(),N,p[n++]);
  next+=(.985-start)/size;''','''  next+=(.985-start)/size;
  if(n&&equal(s.p.begin(),s.p.end(),p[n-1]))return;
  copy_n(s.p.data(),N,p[n++]);''')
# summit_band splits the budget into equal time slices. Here the first
# actual improvement triggers the exchange, retaining the absolute limits.
def passback(s):
 s=replace(s,'''  while(elapsed()<stop){
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
  }''','''  double prior=BEST_F;
  while(elapsed()<stop){
   auto [l,r]=select(s,rng);int a=r-l;
   scan(s,rng,l,l+a,rng.range(2),stop);
   if(BEST_F>prior+1e-12&&net.n){
    net.solve(s,stop,max(0,net.n-960));
    prior=BEST_F;
   }
  }''')
 # Preserve the regular end-of-run opportunity if there is time.
 return s
save('schooner',two_lists(base))
save('skiff',thin(base))
save('ferry',passback(base))
