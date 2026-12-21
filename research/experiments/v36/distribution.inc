struct Distribution{
 Posterior h;
 double base[12][Posterior::dim]={
 COEFFICIENTS
 };
 int period=atoi(envs("SAMPLE","8192")),kind=atoi(envs("FIT","2")),mode=atoi(envs("RENEW","3")),updates=0;
 double next=atof(envs("WAKE",".16")),interval=atof(envs("INTERVAL",".135")),finish=atof(envs("STOP",".95"));
 double mix=atof(envs("COMBINE",".71")),drop0=atof(envs("USED","1.72")),temperature=atof(envs("HEAT","0"));
 double memory=atof(envs("DYNAMIC","0")),arrive=atof(envs("ARRIVE",".68"));
 double total=0;
 ll candidates=0,newOut=0,newIn=0;
 void observe(const State&s,double frac,int sh){
  if(frac>finish)return;
  h.push(s);
  if(frac<next)return;
  double t0=elapsed();next=frac+interval;
  if(!updates++)h.base();h.init(s);
  int id=kind==6?(frac<.41?4:5):kind==7?1:kind;
  const auto*A=base[id],*B=base[id+6];
  const int K=24;
  double rank[505][12];int count[505]={};
  float hist[505];
  double discount=.001+38*min(.01,s.invQG);
  for(int u=0;u<N;u++){
   double best[K];int idx[K],n=0;
   for(int v=0;v<N;v++)if(weight[u][v]>-1e6&&(h.initial[u][v]||h.live[u][v])){
    ++candidates;
    double x=0,y=0;
    if(kind==7){
     x=y=arrive*h.logn[h.live[u][v]]+(1.-arrive)*h.loge[h.enter[u][v]];
    }else{
     auto f=h.feature(s,u,v);
     for(int k=0;k<h.dim;k++)x+=f[k]*A[k],y+=f[k]*B[k];
    }
    bool already=s.pos[u]+1==s.pos[v];
    double r1=(weight[u][v]-alpha*bid[v])*(5./discount),r2=(weight[u][v]-alpha*res[u])*(5./discount);
    hist[v]=x;
    double q=(1.-mix)*r1+mix*x-drop0*already;
    int p=min(K-1,n);
    if(n<K||q>best[p]){
     while(p&&q>best[p-1])best[p]=best[p-1],idx[p]=idx[p-1],p--;
     best[p]=q;idx[p]=v;n=min(K,n+1);
    }
    if(mode&2){
     int &cur=count[v];int c=min(11,cur);
     double z=(1.-mix)*r2+mix*y-drop0*already;
     if(cur<12||z>rank[v][11]){
      while(c&&z>rank[v][c-1])rank[v][c]=rank[v][c-1],invQ[v][c]=invQ[v][c-1],--c;
      rank[v][c]=z;invQ[v][c]=u;cur=min(cur+1,12);
     }
    }
   }
   if(mode&1){
    preferred[u].resize(n);PREFN[u]=n;
    for(int k=0;k<n;k++){
     int i=idx[k];preferred[u][k]=i;
     if(k<5)newOut+=!(h.initial[u][i]&1);
    }
   }
   for(int v:preferred[u])advice0[u][v]=hist[v];
   rerank(s,u);fillQ(u,sh);
  }
  if(mode&2)for(int v=0;v<N;v++){
   nr[v]=count[v];
   for(int i=0;i<min(5,nr[v]);i++)newIn+=!(h.initial[invQ[v][i]][v]&2);
  }
  if(temperature)heatChoice=temperature;
  total+=elapsed()-t0;
 }
} draw0;
