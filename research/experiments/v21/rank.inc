// H(o,p) is the minimum interaction with the freely Smith-sorted remaining jobs.
// In H(u+v)-H(u)-H(v), the self terms of u and v cancel exactly.
static double paid[505][505],lambda1,lambda2;
static void initBound(){
 lambda1=atof(envs("X","1"));lambda2=atof(envs("Y","1"));
 int ix[505];iota(ix,ix+N,0);sort(ix,ix+N,[](int a,int b){return (ll)O[a]*PIN[b]<(ll)O[b]*PIN[a];});
 ll h[505],A[505]={},P[505]={};
 for(int k=0;k<N;k++)A[k+1]=A[k]+O[ix[k]],P[k+1]=P[k]+PIN[ix[k]];
 auto H=[&](ll o,ll w){
  int a=0,b=N;
  while(a<b){int m=(a+b)/2,u=ix[m];if(O[u]*w<o*PIN[u])a=m+1;else b=m;}
  return A[a]*w+o*(P[N]-P[a]);
 };
 for(int i=0;i<N;i++)h[i]=H(O[i],PIN[i]);
 for(int i=0;i<N;i++)for(int j=0;j<N;j++)
  paid[i][j]=(H(O[i]+O[j],PIN[i]+PIN[j])-h[i]-h[j]+max(0LL,(ll)O[i]*PIN[j]-(ll)O[j]*PIN[i]))*INV_B;
}
