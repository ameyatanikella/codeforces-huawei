static void survey(State&s){
 FILE *target=fopen(getenv("TARGET"),"r"),*out=fopen(getenv("SAMPLE"),"wb");
 if(!target||!out)abort();
 int agent[505];
 for(int i=0;i<N;i++){
  if(fscanf(target,"%d",agent+i)!=1)abort();
  agent[i]--;
 }
 fclose(target);forecast.prepare(s);
 for(int i=0;i+1<N;i++){
  int u=agent[i],y=agent[i+1],a=s.pos[u];
  if(s.at(a+1)==y)continue;
  if(!canBeAdj(u,y))abort();
  int basic=1,back=1,oldRank=1000,discount=1;
  auto base=[&](int v){return weight[u][v]-alpha*bid[v];};
  auto rev=[&](int v){return weight[v][y]-alpha*res[v];};
  auto feature=[&](int v){
   return forecast.row(s,u,v);
  };
  auto cheap=[&](const Forecast::Item&f){
   auto x=f.x;
   return x[2]-.62*x[29]-.39*x[5]-.14*x[13]-.11*x[24]-.06*x[6];
  };
  auto goal=feature(y);
  vector<pair<double,int>> order;
  Forecast::Item mem[505];bool include[505]={};
  prior=.06;rent=.05;
  rerank(s,u);
  for(int i=0;i<PREFN[u];i++){
   int v=PREF[24*u+i]&65535;include[v]=true;if(v==y)oldRank=i+1;
  }
  for(int v=0;v<N;v++){
   if(v!=s.at(s.pos[y]-1)&&rev(v)>rev(u))back++;
   if(weight[u][v]<-1e6||v==s.at(a+1))continue;
   basic+=base(v)>base(y);
   mem[v]=feature(v);
   auto key=cheap(mem[v]);discount+=key>cheap(goal);
   order.push_back({-key,v});
   if(abs(s.pos[v]-a)<=7)include[v]=true;
  }
  int n=min(24,(int)order.size());
  partial_sort(order.begin(),order.begin()+n,order.end());for(int h=0;h<n;h++)include[order[h].second]=true;
  fprintf(stderr,"%d,%d,%d,%d,%d,%d,%d\n",basic,back,oldRank,discount,int(order.size()),abs(a+1-s.pos[y]),int(include[y]));
  if(!include[y])continue;
  int m=0;
  for(auto[z,v]:order)m+=include[v];
  fwrite(&m,sizeof(m),1,out);fwrite(&goal,sizeof(goal),1,out);
  for(auto[z,v]:order)if(v!=y&&include[v])fwrite(&mem[v],sizeof(mem[v]),1,out);
 }
 fclose(out);
}
