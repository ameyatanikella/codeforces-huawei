 struct Mark{int x,y,c;};
 vector<Mark> recentMarks;
 int aging[505]={},lastArc[505];
 fill_n(lastArc,N,-1);
 const double level=atof(envs("PEN",".06")),when=atof(envs("WHEN",".52")),rateM=atof(envs("RATE",".055")),offM=atof(envs("OFF",".91"));
 const int everyM=atoi(envs("STEP","131072")),variantM=atoi(envs("MODE","0"));
 auto surcharge=[&](State&z,bool add){
  auto adjust=[&](int x,int y,int d){
   SR[x*N+y]+=d*(1<<17);
   junction[x][y]+=d*(1<<19);
   aug[x][y]+=d;debt+=d;
  };
  z.Ei-=breakage(z);
  for(auto e:recentMarks)adjust(e.x,e.y,-e.c);
  recentMarks.clear();
  if(add){
   pair<double,int> rank[505];
   for(int j=1;j<N;++j){
    int x=z.p[j-1],y=z.p[j];
    aging[x]=lastArc[x]==y?min(10,aging[x]+1):0;
    lastArc[x]=y;
    double w=res[x]+bid[y]-sv(x,y)*z.invQG+.002*rv(x,y);
    if(variantM==1)w=0.;
    if(variantM==2)w=.002*rv(x,y)-sv(x,y)*z.invQG;
    if(variantM==3)w=-abs(w);
    rank[j-1]={-(w+scale*(.04*aging[x]+.07*rng.uni())),j};
   }
   int q=clamp(int(rateM*N),1,N-1);
   nth_element(rank,rank+q,rank+N-1);
   int size=clamp(int(level*scale*500000),1,350);
   for(int j=0;j<q;j++){
    int k=rank[j].second,x=z.p[k-1],y=z.p[k];
    recentMarks.push_back({x,y,size});adjust(x,y,size);
   }
  }
  z.Ei+=breakage(z);z.syncGE();
 };
