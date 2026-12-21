struct Transport {
 static constexpr int M=24;
 struct Pair {int a,b; double mass[M];};
 vector<Pair>edges;
 double prob[505][505],out[505][M],in[505][M],loc[505][M],centroid[505],unit;
 int bins;
 void infer(const State&s,double stop){
  bins=min(M,atoi(envs("BINS","16")));
  int degree=atoi(envs("DEG","32")),steps=atoi(envs("STEPS","16"));
  double temp=atof(envs("TAU",".14")),toll=atof(envs("BILL",".62")),blend=atof(envs("STARTP",".45"));
  double slope=1./max({Qsum+s.G,QG_EST,1.});
  unit=.001+38*slope;
  double T=temp*unit;
  for(int u=0;u<N;u++){
   double best=-1e50;
   for(int j=0;j<bins;j++){
    int l=j*N/bins,r=(j+1)*N/bins,k=(l+r)/2;
    int width=max(0,min(hi[u]+1,r)-max(lo[u],l));
    double c=(PIN[u]*(blend*s.PO[k]+(1-blend)*double(s.PO[N])*k/N)+O[u]*(blend*(s.PP[N]-s.PP[k])+(1-blend)*double(s.PP[N])*(N-k)/N))*INV_B;
    double x=width?log(double(width)/(r-l))-toll*c/T:-1e40;
    loc[u][j]=x;best=max(best,x);
   }
   for(int j=0;j<bins;j++)loc[u][j]=exp(max(-35.,loc[u][j]-best));
  }
  vector<int>dest(N);iota(dest.begin(),dest.end(),0);
  for(int u=0;u<N;u++){
   double row[505];
   for(int v=0;v<N;v++)row[v]=weight[u][v]<-1.e5?-1e10:sv(u,v)*slope-.002*rv(u,v)-res[u]-bid[v];
   int n=min(N,degree);
   partial_sort(dest.begin(),dest.begin()+n,dest.end(),[&](int x,int y){return row[x]>row[y];});
   for(int k=0;k<n;k++){
    int v=dest[k];if(row[v]<-1e5)break;
    double x=exp(clamp(row[v]/T,-35.,22.));
    edges.emplace_back();Pair&e=edges.back();e.a=u;e.b=v;
    for(int t=0;t<bins;t++)e.mass[t]=x*sqrt(loc[u][t]*loc[v][t]);
   }
  }
  double freq[M]={};
  double fee[505][M],pen[505][M]={},adjust[505][M];
  int rounds=atoi(envs("OUTER","3"));
  double rate=atof(envs("BLEND",".6")),constraint=atof(envs("ARC",".32"));
  for(int u=0;u<N;u++)for(int j=0;j<bins;j++){
   int k=(j*N/bins+(j+1)*N/bins)/2;
   fee[u][j]=(PIN[u]*(blend*s.PO[k]+(1-blend)*double(s.PO[N])*k/N)+O[u]*(blend*(s.PP[N]-s.PP[k])+(1-blend)*double(s.PP[N])*(N-k)/N))*INV_B;
  }
  for(int round=0;round<rounds;round++){
  for(int iter=0;iter<steps;iter++){
   if(elapsed()>stop)break;
   memset(out,0,sizeof out);memset(in,0,sizeof in);
   for(auto&e:edges)for(int j=0;j<bins;j++)out[e.a][j]+=e.mass[j],in[e.b][j]+=e.mass[j];
   fill_n(freq,bins,0.);
   for(int u=0;u<N;u++){
    double sum=0;
    for(int j=0;j<bins;j++){
     double a=out[u][j]+1e-28,b=in[u][j]+1e-28;
     double q=sqrt(a*b);
     sum+=q;loc[u][j]=q;
    }
    centroid[u]=0;
    for(int j=0;j<bins;j++){
     double r=loc[u][j]/sum;
     freq[j]+=r;centroid[u]+=r*(j+.5)*N/bins;
     loc[u][j]=r;
     out[u][j]=sqrt(r/(1e-28+out[u][j]));
     in[u][j]=sqrt(r/(1e-28+in[u][j]));
    }
   }
   for(int j=0;j<bins;j++)freq[j]=sqrt(double(N)/bins/(freq[j]+1.e-6));
   for(auto&e:edges)for(int j=0;j<bins;j++)e.mass[j]*=out[e.a][j]*in[e.b][j]*freq[j];
  }
  if(round+1>=rounds||elapsed()>stop)break;
  double length[M+1]={},pin[M+1]={};
  for(int u=0;u<N;u++)for(int j=0;j<bins;j++){
   length[j+1]+=O[u]*loc[u][j];pin[j+1]+=PIN[u]*loc[u][j];
  }
  for(int j=0;j<bins;j++)length[j+1]+=length[j],pin[j+1]+=pin[j];
  for(int u=0;u<N;u++){
   double bound[M]={};
   for(int v:pred[u]){
    double p=0;
    for(int j=bins-1;j>=0;--j){bound[j]+=p;p+=loc[v][j];}
   }
   for(int v:succ[u]){
    double p=0;
    for(int j=0;j<bins;j++){bound[j]+=p;p+=loc[v][j];}
   }
   for(int j=0;j<bins;j++){
    double target=(PIN[u]*.5*(length[j]+length[j+1])+O[u]*(pin[bins]-.5*(pin[j]+pin[j+1])))*INV_B;
    double dc=rate*(target-fee[u][j]),db=rate*(bound[j]-pen[u][j]);
    fee[u][j]+=dc;pen[u][j]+=db;
    adjust[u][j]=exp(clamp(-.5*(toll*dc+constraint*unit*db)/T,-8.,8.));
   }
  }
  for(auto&e:edges)for(int j=0;j<bins;j++)e.mass[j]*=adjust[e.a][j]*adjust[e.b][j];
  }
  for(auto&e:edges)prob[e.a][e.b]=accumulate(e.mass,e.mass+bins,0.);
 }
};
static Transport model;
