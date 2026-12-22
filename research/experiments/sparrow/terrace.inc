// Treat the desired neighbors u and v as one two-job piece. With all
// other jobs in their current order, find the least costly legal gap for
// that piece. The two extracted slots split the gap set into three ranges.
struct Terrace{
 int mode=0;
 int lp[505][2],rp[505][2];
 int lo0[3][505],hi0[3][505];
 ll single[505];
 DIAG
 static ll phi(const State&s,int k,ll o,ll p){return p*s.PO[k]-o*s.PP[k];}
 void prepare(const State&s){
  for(int u=0;u<N;u++){
   int *l=lp[u],*r=rp[u];
   l[0]=l[1]=-1;r[0]=r[1]=N;
   for(int x:pred[u]){
    int a=s.pos[x];
    if(a>l[0])l[1]=l[0],l[0]=a;else l[1]=max(l[1],a);
   }
   for(int x:succ[u]){
    int a=s.pos[x];
    if(a<r[0])r[1]=r[0],r[0]=a;else r[1]=min(r[1],a);
   }
   if(mode&8){
    ll cur=phi(s,s.pos[u],O[u],PIN[u]),best=cur;
    for(int j=max(lo[u],l[0]+1);j<=min(hi[u]+1,r[0]);j++){
     int k=j-(j>s.pos[u]);if(k>=lo[u]&&k<=hi[u])best=min(best,phi(s,j,O[u],PIN[u]));
    }
    single[u]=best-cur;
   }
  }
  for(int x=1;x<=2;x++){
   lo0[x][0]=0;hi0[x][0]=0;
   for(int i=0;i<N;i++){
    int u=s.p[i];
    lo0[x][i+1]=lo0[x][i]+(i-x<lo[u]);
    hi0[x][i+1]=hi0[x][i]+(i+x>hi[u]);
   }
  }
 }
 ll pairCost(const State&s,int u,int v){
  int i=s.pos[u],j=s.pos[v],a=min(i,j),b=max(i,j);
  int bot=max(lo[u],lo[v]-1),top=min(hi[u],hi[v]-1);
  int f=1+max(lp[u][0],lp[v][lp[v][0]==i]);
  int g=min(rp[u][rp[u][0]==j],rp[v][0]);
  ll offset=phi(s,i,O[u],PIN[u])+phi(s,j,O[v],PIN[v]);
  ll cross=O[u]*PIN[v]-O[v]*PIN[u];
  ll INF=1LL<<61,best=INF;
  int arg=-1;
  for(int part=0;part<3;part++){
   int l=max({bot+part,f,!part?0:part==1?a+1:b+1});
   int h=min({top+part,g,!part?a:part==1?b:N});
   if(l>h)continue;
   ll t=0;
   int pick=-1;
   for(int k=l;k<=h;k++){
    if(mode&4){
     if(!part?(hi0[2][a]!=hi0[2][k]||hi0[1][b]!=hi0[1][a+1]):
        part==1?(lo0[1][k]!=lo0[1][a+1]||hi0[1][b]!=hi0[1][k]):
                  (lo0[1][b]!=lo0[1][a+1]||lo0[2][k]!=lo0[2][b+1]))continue;
    }
    ll z=phi(s,k,O[u]+O[v],PIN[u]+PIN[v]);
    if(pick<0||z<t)pick=k,t=z;
   }
   if(pick<0)continue;
   ll value=t-offset+cross*((i<j)-(i<pick)+(j<pick));
   if(value<best)best=value,arg=pick-part;
  }
  AUDIT
  return best;
 }
 void fit(const State&s){
  if(!(mode&1))return;
  prepare(s);
  double h=mode&16?.13:mode&32?.70:.32;
  double cap=mode&64?.33:.92;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   double &y=weight[u][v];
   if(y<-100.)continue;
   double join=sv(u,v)*s.invQG-.002*rv(u,v);
   if(join+scal*(mode&128?1.:.4)<res[u]+bid[v])continue;
   ll t=pairCost(s,u,v);
   double cost=min(cap*scal,max(-.25*scal,(t-single[u]-single[v])*INV_B));
   if(mode&2)y=.3*y+.7*(join-.075*tax[u][v]-h*cost);
   else y-=h*cost;
  }
 }
} terrace;
