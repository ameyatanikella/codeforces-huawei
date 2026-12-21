// Recompute pair prices around the present path. A row and column are
// separate markets. Two displaced links give a baseline for forming one
// new link, while a temporary third cut pays the displacement charge.
struct Market{
 static constexpr int K=40;
 int cnt[505],node[505][K],back[505][K],size[505];
 float price[505][K],gain[505][K];
 double row[505],col[505];
 double scale,cost,elastic,flow,move;
 int steps,refresh,deg;
 void init(){
  cost=atof(envs("COST",".5"));elastic=atof(envs("ELASTIC",".12"));
  flow=atof(envs("FLOW",".65"));move=atof(envs("MOVE",".32"));
  deg=atoi(envs("K","28"));steps=atoi(envs("STEPS","5"));
  refresh=atoi(envs("FREQ","65536"));
  for(int i=0;i<N;++i){
   int r[505],n=0;
   for(int j=0;j<N;j++)if(weight[i][j]>-1.)r[n++]=j;
   cnt[i]=min(n,deg);
   partial_sort(r,r+cnt[i],r+n,[&](int a,int b){return weight[i][a]-.72*bid[a]>weight[i][b]-.72*bid[b];});
   copy_n(r,cnt[i],node[i]);row[i]=res[i];col[i]=bid[i];
  }
 }
 void update(const State&s,double b){
  double scale=.001+38*min(.01,s.invQG),unit=1./scale;
  double f=INV_B*unit*b;
  for(int u=0;u<N;u++){
   int i=s.pos[u]+1;
   for(int a=0;a<cnt[u];a++){
    int v=node[u][a],j=s.pos[v];
    ll o=s.PO[j]-s.PO[i],p=s.PP[j]-s.PP[i];
    double x=(o*PIN[u]-p*O[u])*f,y=(p*O[v]-o*PIN[v])*f;
    double base=unit*(sv(u,v)*s.invQG-.002*rv(u,v));
    double d=0.;
    if(i!=j){
     double h=x*cost+elastic*WindowPenalty::distance(u,j-1),
            l=y*cost+elastic*WindowPenalty::distance(v,i);
     d=min({h,l,.5*cost*(x+y)+.05*abs(i-j)});
     d=clamp(d,-.48,.9)+.09*min(1.,abs(i-j)*.016);
    }
    gain[u][a]=base-d;
    price[u][a]=x<y;
   }
  }
  double p0[505],p1[505];
  for(int it=0;it<steps;it++){
   bool rev=it&1;
   fill_n(p0,N,-1e8);fill_n(p1,N,-1e8);
   for(int i=0;i<N;i++)for(int k=0;k<cnt[i];k++){
    int j=node[i][k],u=rev?j:i;
    double q=gain[i][k]*scale-(rev?row[i]:col[j]);
    if(q>p1[u]){p1[u]=min(p0[u],q);p0[u]=max(p0[u],q);}
   }
   for(int i=0;i<N;i++){
    double &z=rev?col[i]:row[i];
    if(p1[i]>-1.)z+=.55*(.6*p0[i]+.4*p1[i]-z);
   }
  }
  double val[505][12];
  fill_n(size,N,0);
  for(int u=0;u<N;++u){
   auto *a=PREF.data()+u*24;
   double key[24];
   double lost=0;if(s.pos[u]+1<N){
    int v=s.p[s.pos[u]+1];lost=(sv(u,v)*s.invQG-.002*rv(u,v)-col[v])*unit;
   }
   int n=0;
   for(int k=0;k<cnt[u];++k){
    int v=node[u][k],i=s.pos[v]-1;
    double x=gain[u][k];
    double old=0;
    if(i>=0){int p=s.p[i];old=(sv(p,v)*s.invQG-.002*rv(p,v)-row[p])*unit;}
    double q=x-flow*col[v]*unit-(1.-flow)*old-.60*(i==s.pos[u])-.1*(i<0?0:trust[s.p[i]]/16.);
    double r=x-flow*row[u]*unit-(1.-flow)*lost-.60*(i==s.pos[u]);
    int t=n;
    if(t<24||q>key[23]){
     t=min(t,23);
     while(t&&key[t-1]<q)key[t]=key[t-1],a[t]=a[t-1],t--;
     key[t]=q;a[t]=v+(price[u][k]?65536:131072);
     if(n<24)n++;
    }
    int &sz=size[v];t=sz;
    if(t<12||r>val[v][11]){
     t=min(t,11);
     while(t&&val[v][t-1]<r)val[v][t]=val[v][t-1],back[v][t]=back[v][t-1],--t;
     val[v][t]=r;back[v][t]=u;if(sz<12)++sz;
    }
   }
   PREFN[u]=n;
  }
  for(int v=0;v<N;v++){
   if(size[v]>=3){nr[v]=size[v];copy_n(back[v],size[v],invQ[v]);}
   res[v]+=move*(row[v]-res[v]);bid[v]+=move*(col[v]-bid[v]);
  }
 }
} market;
