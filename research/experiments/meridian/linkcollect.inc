 // Only synthetic solver routes are supplied to this standalone utility.
 int num=readInt();int count=0,covered=0; 
 vector<int>p(N);vector<array<int,505>> child(num);
 for(int t=0;t<=num;t++){
  vector<int>tmp(N);
  for(int i=0;i<N;i++)tmp[i]=readInt()-1;
  if(!validOrder(tmp))return 2;
  if(!t)p=tmp;
  else{
   auto&r=child[t-1];r.fill(-1);
   for(int i=1;i<N;i++)r[tmp[i-1]]=tmp[i];
  }
 }
 State s;s.init(p);
 edgePrices(s.invQG);alternatives(s);linkmap.prep(s);
 for(int u=0;u<N;u++){
  auto&lm=linkmap;
  vector<int>candidates;
  int total=0;
  int y[505]={};
  for(int t=0;t<num;t++){
   int v=child[t][u];
   if(v>=0&&lm.last[u]!=v)y[v]++,total++;
  }
  if(!total)continue;
  count+=total;
  for(int v=0;v<N;v++)if(v!=lm.last[u]&&weight[u][v]>-10)candidates.push_back(v);
  int len=min(28,int(candidates.size()));
  auto val=[&](int v){return lm.f[u][v]-.12*min(tax[u][v]*lm.rec,1.)-.17*abs(s.pos[u]+1-s.pos[v])/N;};
  partial_sort(candidates.begin(),candidates.begin()+len,candidates.end(),[&](int a,int b){return val(a)>val(b);});
  int n=0;
  for(int i=0;i<len;i++)n+=y[candidates[i]];
  covered+=n;
  if(!n||len<2)continue;
  fwrite(&len,sizeof(len),1,stdout);
  for(int i=0;i<len;i++){
    int v=candidates[i];
    float w=float(y[v])/num;
    auto x=lm.get(s,u,v);
    fwrite(&w,sizeof(float),1,stdout);
    fwrite(x.data(),sizeof(float),LinkMap::F,stdout);
  }
 }
 fprintf(stderr,"%d %d\n",count,covered);
 return 0;
}
