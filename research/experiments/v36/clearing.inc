// Minimize the true change in the pair bill when placing u,v together,
// leaving all other jobs in order. Only the two moved jobs' own windows
// and direct dependencies are enforced in this measurement.
struct Clearing{
 float fee[505][505]={},bias[505][505]={};ll f[505][505],best[505];
 int first[505],last[505],pred2[505],succ2[505];
 int mask=atoi(envs("BILL","1")),interval=atoi(envs("PACE","1048576"));
 double weight=atof(envs("WEIGHT","1.7")),regret=atof(envs("BASE","0")),prohibit=atof(envs("HARD",".41")),prior=atof(envs("TAX","0"));
 ll pairs=0,bad=0,frames=0;
 void prepare(const State&s){
  for(int i=0;i<N;i++){
   ll b=s.PO[s.pos[i]]*PIN[i]-s.PP[s.pos[i]]*O[i];
   int a=-1,c=-1,d=N,e=N;
   if(mask&1){
    for(int u:pred[i]){int x=s.pos[u];if(x>a)c=a,a=x;else c=max(c,x);}
    for(int u:succ[i]){int x=s.pos[u];if(x<d)e=d,d=x;else e=min(e,x);}
   }
   first[i]=a;pred2[i]=c;last[i]=d;succ2[i]=e;
   for(int k=0;k<=N;k++)f[i][k]=s.PO[k]*PIN[i]-s.PP[k]*O[i]-b;
   int left=max(a+1,lo[i]+(lo[i]>s.pos[i]));
   int right=min(d,hi[i]+(hi[i]>=s.pos[i]));
   best[i]=left>right?0:*min_element(f[i]+left,f[i]+right+1);
  }
 }
 ll price(const State&s,int u,int v)const{
  int x=s.pos[u],y=s.pos[v];
  int a=max(first[u],first[v]==x?pred2[v]:first[v])+1;
  int b=min(last[v],last[u]==y?succ2[u]:last[u]);
  int l=max(lo[u],lo[v]-1),r=min(hi[u],hi[v]-1);
  if(mask&2)l=0,r=N-2;
  ll high=ll(1)<<61,change=O[u]*PIN[v]-O[v]*PIN[u];
  auto region=[&](int i,int j,int minus,ll delta){
   i=max({i,l+minus,a});j=min({j,r+minus,b});
   if(i>j)return;
   ll t=ll(1)<<61;
   for(int k=i;k<=j;k++)t=min(t,f[u][k]+f[v][k]);
   high=min(high,t+delta);
  };
  region(0,min(x,y),0,x<y?change:0);
  region(min(x,y)+1,max(x,y),1,x<y?0:change);
  region(max(x,y)+1,N,2,x<y?change:0);
  return high;
 }
 void update(const State&s){
  if(!mask)return;
  ++frames;prepare(s);double price0=INV_B/(.001+38*min(.01,s.invQG));
  for(int i=0;i<N;i++)for(int j:preferred[i]){
   ll q=price(s,i,j);bool unavailable=q==(ll(1)<<61);bad+=unavailable;pairs++;
   double z=(q-regret*(best[i]+best[j]))*price0;
   fee[i][j]=unavailable?prohibit:clamp(z,-.95,1.57);
   bias[i][j]=unavailable?0.:clamp(q*price0,-.75,1.36);
  }
 }
} clearing;
