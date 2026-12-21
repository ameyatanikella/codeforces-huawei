 if(argc!=4)return 2;
 const int count=3;
 int outgoing[count][505],in[count][505];
 for(int i=0;i<count;i++){
  int l=-1;auto f=fopen(argv[i+1],"r");if(!f)return 3;
  vector<int>a;
  fill_n(outgoing[i],N,-1);fill_n(in[i],N,-1);
  for(int k=0;k<N;k++){
   int v;if(fscanf(f,"%d",&v)!=1)return 4;
   v--;if(v<0||v>=N)return 5;a.push_back(v);
   if(l>=0)outgoing[i][l]=v,in[i][v]=l;
   l=v;
  }
  fclose(f);
  if(!validOrder(a)||fullCost(a)>B)return 6;
 }
 static double near0[505][505];double unit=.001+38*min(.01,1./QG_EST);
 for(int a=0;a<N;a++)for(int b=0;b<N;b++)if(weight[a][b]>-1e5)near0[a][b]=matching.affinity(a,b);
 int step=0;
 auto evaluate=[&](int kind,double scale,double penalty,int variant,double price,double link,double inverse){
  double error=0,err2=0;
  if(kind){
   matching.scale=scale;matching.bias=penalty;matching.rule=variant;
   matching.calc(1./QG_EST);
   for(int i=0;i<=N;++i){
    double z=0,y=0;
    for(int j=0;j<=N;j++){
     z+=matching.mass[i][j]*matching.r[i]*matching.c[j];
     y+=matching.mass[j][i]*matching.r[j]*matching.c[i];
    }
    error+=abs(z-1);err2+=abs(y-1);
   }
   if(!isfinite(error)||!isfinite(err2)||err2>1e-6)return 1;
  }
  // Evaluate the ordering of one orientation and of its transpose.
  double p=scale*unit;
  if(kind)p=matching.temperature;
  for(int dir=0;dir<2;dir++){
   struct Stat {double n=0,loss=0,first=0,top=0,shortlist=0,all=0,rr=0;};
   Stat scores[2][2];
   for(int i=0;i<N;i++){
    double val[505],z=-1e60;
    for(int j=0;j<N;j++){
     int u=dir?j:i,v=dir?i:j;
     double pr=dir?res[u]:bid[v];
     if(kind)pr+=price*((dir?matching.u[u]:matching.v[v])-pr);
     val[j]=(weight[u][v]-inverse*pr)/p+link*near0[u][v];z=max(z,val[j]);
    }
    double den=0;
    for(int j=0;j<N;j++)if(val[j]>z-40)den+=exp(val[j]-z);
    for(int q=0;q<2;q++){
     int v=dir?in[q][i]:outgoing[q][i],prev=dir?in[2][i]:outgoing[2][i];
     if(v<0)continue;
     if(weight[dir?v:i][dir?i:v]<-1e5)return 2;
     int rk=0;for(int j=0;j<N;j++)rk+=val[j]>val[v];
     double surprisal=log(den)+z-val[v];
     for(int mask=0;mask<=int(v!=prev);mask++){
      auto &a=scores[q][mask];
      a.n++;a.loss+=surprisal;a.first+=rk<1;a.top+=rk<5;a.shortlist+=rk<12;a.all+=rk<24;a.rr+=1./(1+rk);
     }
    }
   }
   for(int q=0;q<2;q++)for(int j=0;j<2;j++){
    auto &a=scores[q][j];
    if(!a.n)continue;
    printf("%d %d %d %d %.6g %.9g %.9g %.9g %.9g %.9g %.9g %.6g %.6g\n",step,q,dir,j,a.n,a.loss/a.n,a.first/a.n,a.top/a.n,a.shortlist/a.n,a.all/a.n,a.rr/a.n,p/unit,error/(N+1));
   }
  }
  ++step;return 0;
 };
 for(double scale:{.053,.089,.16,.29}){
  if(evaluate(0,scale,0,0,0,0,.72))return 9;
  if(evaluate(0,scale,0,0,0,.68,.72))return 10;
  if(evaluate(1,scale,0,0,.86,0,.72))return 11;
  if(evaluate(1,scale,.6,0,.86,.68,.72))return 12;
  if(evaluate(1,scale,.6,0,1.,.6,1.))return 13;
 }
 if(evaluate(1,.089,.6,1,.86,.68,.72))return 14;
 if(evaluate(1,.16,.6,1,.86,.68,.72))return 15;
 return 0;
