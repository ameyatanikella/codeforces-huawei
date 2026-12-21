void inspect(string name,string peer,FILE *target,int seed,int rate){
 auto t=get(name,N);if(t.size()<60)return;
 auto q=readOutput(name,N),r=readOutput(peer,N);
 int same=0;for(int i=0;i<N;i++)same+=q.next[i]==r.next[i];
 if(same>.985*N)return;
 auto&h=book0;
 for(int i=0;i<N;i++){
  fill_n(h.live[i],N,0);fill_n(h.enter[i],N,0);fill_n(h.latest[i],N,0);fill_n(h.bin[i],N,0);
 }
 h.seen=0;h.base();
 struct Item{int a,b;Posterior::Feature f;};
 vector<Item> edges;
 int k=0;State s;
 for(int stage:{13,30,50,70,90}){
  while(k<int(t.size())&&100*t[k].fraction<=stage){
   auto&x=t[k++];s.p.assign(x.id,x.id+N);
   h.push(s);
  }
  if(h.seen<1)continue;
  auto cur=s.p;s.init(cur);
  edgePrices(s.invQG);h.init(s);
  vector<vector<int>> out(N),in(N);
  edges.clear();
  vector<int> I(N),J(N);
  for(int u=0;u<N;u++){
   I[u]=r.next[u];
   if(I[u]!=N)J[I[u]]=u;
  }
  J[r.id[0]]=N;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)if((h.initial[u][v]||h.live[u][v])&&weight[u][v]>-1e6&&s.pos[u]+1!=s.pos[v]){
   out[u].push_back(edges.size());in[v].push_back(edges.size());
   edges.push_back({u,v,h.feature(s,u,v)});
  }
  for(int rev:{0,1})for(int j=0;j<N;j++){
   if(int((unsigned(j*55349+N*7+seed*22489+stage*191+rev*317)*2654435761u>>9)%rate))continue;
   const auto&ids=rev?in[j]:out[j];int answer=rev?J[j]:I[j];
   if(answer==N||(rev?s.pos[answer]+1==s.pos[j]:s.pos[j]+1==s.pos[answer]))continue;
   int p=-1,n=ids.size();
   for(int a=0;a<n;a++){
    auto&e=edges[ids[a]];if((rev?e.a:e.b)==answer)p=a;
   }
   int hdr[]={stage,seed,rev,n,p};fwrite(hdr,4,5,target);
   if(p>=0)for(int a:ids)fwrite(edges[a].f.data(),4,h.dim,target);
  }
 }
}
