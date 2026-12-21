static void coverage37(State&st,RNG&rng,FILE *source){
 int times,n,index=0;
 while(fscanf(source,"%d%d",&times,&n)==2){
  vector<int>order(n);for(int &t:order)if(fscanf(source,"%d",&t)!=1)abort();
  int l=*min_element(order.begin(),order.end()),r=l+n;
  vector<int>target=st.p,rank(N);
  for(int i=0;i<n;i++)target[l+i]=st.p[order[i]],rank[order[i]]=l+i;
  if(!validOrder(target)||fullCost(target)>B)abort();
  double diff=100*(exp(scoreF(target))-exp(st.F()))/U;
  if(diff<=1.e-9)continue;
  vector<int>cuts={l};
  for(int i=l+1;i<r;i++)if(rank[i]!=rank[i-1]+1)cuts.push_back(i);
  cuts.push_back(r);
  // Minimum number of increasing queues by patience sorting.
  vector<int>end;
  for(int i:cuts)if(i<r){
   int h=-rank[i];
   auto pos=lower_bound(end.begin(),end.end(),h);
   if(pos==end.end())end.push_back(h);else *pos=h;
  }
  for(int k=4;k<=6;k++)for(int style=0;style<5;style++)for(int truecuts=0;truecuts<2;truecuts++){
   int available=0,visited=0,possible=0,included=0,fit=0,states=0,bestmiss=N;
   int runs=int(cuts.size())-1;
   for(int t=0;t<48;t++){
    auto&z=weave;z.tracks=k;z.style=style;z.pieces=15;
    if(truecuts&&runs>32)continue;
    z.force=truecuts?&cuts:nullptr;
    z.chooseFixed(st,rng,l,r);z.force=nullptr;
    int miss=0;
    for(int c:cuts)if(!binary_search(z.cut,z.cut+z.m+1,c))++miss;
    ++available;
    if(miss){if(miss<bestmiss)bestmiss=miss;continue;}
    ++included;
    int count[6]={},last[6]={},conflict=0;
    for(int j=0;j<z.m;j++){
     int q=z.members[j],v=rank[z.cut[j]];count[q]++;
     conflict+=last[q]>v;last[q]=v;
    }
    int cells=1;
    for(int a:count)cells*=a+1;
    states+=cells;fit+=cells<=z.H;
    if(conflict<bestmiss)bestmiss=conflict;
    if(!conflict)++possible;
    if(!conflict&&cells<=z.H)++visited;
   }
   if(visited&&end.size()>size_t(k))abort();
   printf("%d %d %d %d %.12f %d %d %d %d %d %d %d %d %d %d %d %d %d\n",index,times,l,n,diff,runs,int(end.size()),k,style,truecuts,available,visited,possible,included,fit,states,bestmiss,r);
  }
  ++index;
 }
}
