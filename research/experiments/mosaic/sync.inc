struct TimedGraph{
 struct Edge{int u,v,l,h,base;float value;};
 vector<Edge> e;
 vector<int> in[505],out[505];
 struct Cell{float x,y;};
 struct Ranks{
  float a,b;int id;
  void reset(float val){a=b=val;id=-1;}
  void offer(float z,int i){
   if(z>a){b=a;a=z;id=i;}
   else if(z>b)b=z;
  }
  float without(int i)const{return id==i?b:a;}
 };
 vector<Cell> p;
 int ids[505][505];
 float hint[505][505],cost[505][505],rent[505],pos[505];
 double scale;
 void add(int u,int v){
  if(ids[u][v])return;
  int l=max(lowP[u],lowP[v]-1),h=min(highP[u],highP[v]-1);
  if(h<l)return;
  int i=e.size();
  ids[u][v]=i;
  float val=(sv(u,v)/QG_EST-.002*rv(u,v)-res[u]-bid[v])/scale;
  e.push_back({u,v,l,h,int(p.size()),val});
  out[u].push_back(i);in[v].push_back(i);
  for(int k=l;k<=h;k++)p.push_back({0,0});
 }
 void build(){
  if(N<50)return;
  double start=elapsed();
  int lim=clamp(atoi(envs("DEGREE","7")),2,22);
  int steps=atoi(envs("STEPS","10"));
  float gamma=atof(envs("PRICE",".24")),step=atof(envs("STEP",".007"));
  float f=atof(envs("FACTOR","2.2"));
  scale=.001+38/QG_EST;
  e.push_back({});
  for(int u=0;u<N;u++){
   int rank[505],z=0;
   for(int k=lowP[u];k<=highP[u];k++)cost[u][k]=min(20.,gamma*prof[u][k]*INV_B/scale);
   for(int v:preferred[u])if(z++<lim)add(u,v);
   z=0;for(int v=0;v<N;v++)if(weight[v][u]>-10)rank[z++]=v;
   int q=min(lim,z);
   partial_sort(rank,rank+q,rank+z,[&](int a,int b){return weight[a][u]-res[a]>weight[b][u]-res[b];});
   for(int j=0;j<q;j++)add(rank[j],u);
  }
  int rounds=0;
  for(int round=0;round<steps;round++){
   if(round&&elapsed()-start>.16)break;
   ++rounds;
   float load[506]={};
   for(int u=0;u<N;u++){
    Ranks a[505],b[505];float fee[505];
    int l=lowP[u],h=highP[u];
    for(int k=l;k<=h;k++){
     a[k].reset(k?-.33f:float(-bid[u]/scale));
     b[k].reset(k<N-1?-.33f:float(-res[u]/scale));
     fee[k]=cost[u][k]+rent[k];
    }
    for(int i:in[u]){
     auto&g=e[i];
     for(int k=g.l,j=g.base;k<=g.h;k++,j++)a[k+1].offer(p[j].x+g.value,i);
    }
    for(int i:out[u]){
     auto&g=e[i];
     for(int k=g.l,j=g.base;k<=g.h;k++,j++)b[k].offer(p[j].y+g.value,i);
    }
    float best=-1.e8;int arg=l;
    for(int k=l;k<=h;k++){
     float value=a[k].a+b[k].a-fee[k];
     if(value>best)best=value,arg=k;
    }
    int L=a[arg].id,R=b[arg].id;
    float altL=-1e8,altR=-1e8;
    for(int k=l;k<=h;k++){
     altL=max(altL,a[k].without(L)+b[k].a-fee[k]);
     altR=max(altR,b[k].without(R)+a[k].a-fee[k]);
    }
    pos[u]=arg;
    int lo=max(0,arg-6),hi=min(N,arg+7);
    float bucket=1.f/(hi-lo);load[lo]+=bucket;load[hi]-=bucket;
    for(int i:in[u]){
     auto&g=e[i];float q=L==i?altL:best;
     for(int k=g.l,j=g.base;k<=g.h;k++,j++){
      float h=b[k+1].a-fee[k+1]-q;
      p[j].y+=.5f*(max(-1.5f,h)-p[j].y);
     }
    }
    for(int i:out[u]){
     auto&g=e[i];float q=R==i?altR:best;
     for(int k=g.l,j=g.base;k<=g.h;k++,j++){
      float h=a[k].a-fee[k]-q;
      p[j].x+=.5f*(max(-1.5f,h)-p[j].x);
     }
    }
   }
   float v=0;
   for(int k=0;k<N;k++){
    v+=load[k];rent[k]=clamp(.97f*rent[k]+step*(v-1.f),-.2f,.2f);
   }
  }
  float loss=atof(envs("FALL",".17"));
  for(int u=0;u<N;u++)for(int v:preferred[u])hint[u][v]=-loss*f;
  for(size_t i=1;i<e.size();i++){
   auto&g=e[i];float best=-1e8;
   for(int j=g.base;j<=g.base+g.h-g.l;j++)best=max(best,p[j].x+p[j].y);
   hint[g.u][g.v]=f*clamp(best+.8f*g.value,-1.f,1.f);
  }
  fprintf(stderr,"timed %d %zu %zu %.5f\n",rounds,e.size(),p.size(),elapsed()-start);
 }
};
static TimedGraph timetable;
