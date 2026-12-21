// Compute all predictions without seeing the other route. The evaluation
// only uses changed edges, and drops the current successor consistently.
static void testBasin(const State&s){
 int mode=atoi(envs("MODE","0"));
 prior=.06;rent=.05;
 basin.init(mode);
 for(int i=0;i<N;i++)rerank(s,i);
 basin.solve(s);
 auto label=s.p;
 FILE *fp=fopen(getenv("TARGET"),"r");if(!fp)abort();
 for(int &v:label){if(fscanf(fp,"%d",&v)!=1)abort();--v;}
 fclose(fp);
 if(!validOrder(label)||fullCost(label)>B)abort();
 struct Stats{int n=0,top=0,top3=0,top6=0,top12=0,found=0,rank=0;double rr=0.;};
 Stats list[8];
 for(int k=0;k+1<N;k++){
  int i=label[k],j=label[k+1],u=s.at(s.pos[i]+1);
  if(j==u)continue;
  auto&row=preferred[i];
  bool have=find(row.begin(),row.end(),j)!=row.end();
  for(int t=0;t<8;t++){
   auto value=[&](int v){
    double x=originalRank[i][v],y=basin.belief(i,v);
    switch(t){
     case 0:return x;
     case 1:return y;
     case 2:return x+y*.27;
     case 3:return x+y*.64;
     case 4:return x+1.35*y;
     case 5:return x-y*.36;
     case 6:return weight[i][v]-alpha*bid[v];
     default:return x*.1+log(1.e-9+basin.probEdge[i][v]);
    }
   };
   int r=have?1:999;
   if(have)for(int v:row)if(v!=u&&v!=j)r+=value(v)>value(j)||(value(v)==value(j)&&v<j);
   auto&z=list[t];
   z.n++;z.top+=r==1;z.top3+=r<=3;z.top6+=r<=6;z.top12+=r<=12;
   if(have)z.found++,z.rr+=1./r,z.rank+=r;
  }
 }
 for(int t=0;t<8;t++){
  auto z=list[t];
  fprintf(stderr,"basinTest %d %d %d %d %d %d %d %d %d %.10g %.6g %.6g %.6g\n",mode,t,z.n,z.found,z.top,z.top3,z.top6,z.top12,z.rank,z.rr,basin.massError,basin.flowError,basin.spent);
 }
}
