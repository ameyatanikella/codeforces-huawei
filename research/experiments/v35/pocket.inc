// Reorder one contiguous interval with fixed membership and fixed outside
// endpoints. Only the two boundary arcs and the internal objectives vary.
// Use one bit per local agent to test which direct arcs cross a cut.
static void pocket(State&s,RNG&rng,int L,int m,int steps,double deadline,double heat,int style){
 using Bits=uint64_t;
 int id[505],v[66],q[66],good[66],lo0[64],hi0[64];
 ll o[64],p[64],po[65]={},pp[65]={};
 Bits incoming[64]={},outgoing[64]={},mask[65]={};
 double w[66][66];
 for(int i=0;i<m;i++){
  int x=v[i]=s.p[L+i];id[x]=i;
  o[i]=O[x];p[i]=PIN[x];
  po[i+1]=po[i]+o[i];pp[i+1]=pp[i]+p[i];
  lo0[i]=lo[x]-L;hi0[i]=hi[x]-L;
  q[i+1]=i;mask[i+1]=mask[i]^(1ULL<<i);
 }
 v[m]=s.at(L-1);v[m+1]=s.at(L+m);
 q[0]=m;q[m+1]=m+1;
 for(int i=0;i<m;i++)for(int y:succ[v[i]])if(s.pos[y]<L+m){
  outgoing[i]|=1ULL<<id[y];incoming[id[y]]|=1ULL<<i;
 }
 for(int i=0;i<m+2;i++)for(int j=0;j<m+2;j++)
  w[i][j]=s.invQG*sv(v[i],v[j])-.002*rv(v[i],v[j]);
 const double scale=.001+38*min(.01,s.invQG);
 double high=0,val=0,T=0,pressure=0;
 int penalty=0;
 ll bill=s.cost;
 auto cost=[&](int j,int k){return max({lo0[j]-k,k-hi0[j],0});};
 for(int it=0;it<steps;it++){
  if(!(it&255)){
   if(elapsed()>=deadline)break;
   double frac=it/double(steps);
   T=scale*heat*exp(-2.6*frac);pressure=scale*(.05+frac*frac*.6);
  }
  Bits r=rng.next();
  int a=int((uint64_t(uint32_t(r))*m)>>32),c=int(((r>>32)*m)>>32);
  if(a==c)continue;
  if(a>c)swap(a,c);
  ++c;
  int len=1+min(c-a-2,__builtin_ctz((unsigned(r>>8)&15)|16u));
  int b=r&1?a+len:c-len;
  int x=q[a],y=q[b],z=q[c],u=q[a+1],t=q[b+1],h=q[c+1];
  double change=w[x][t]+w[z][u]+w[y][h]-w[x][u]-w[y][t]-w[z][h];
  ll dc=(po[c]-po[b])*(pp[b]-pp[a])-(pp[c]-pp[b])*(po[b]-po[a]);
  change-=dc*INV_B;
  double credit=change+T*coins[(r>>16)&4095];
  if(credit+pressure*penalty<=0||bill+dc>B)continue;
  Bits cross=0;
  if(b-a<c-b){
   for(int k=a;k<b;k++)cross|=outgoing[q[k+1]];
   if(cross&(mask[c]^mask[b]))continue;
  }else{
   for(int k=b;k<c;k++)cross|=incoming[q[k+1]];
   if(cross&(mask[a]^mask[b]))continue;
  }
  int diff=0;
  for(int k=a;k<c;k++){
   int j=q[k+1];diff+=cost(j,k+(k<b?c-b:a-b))-cost(j,k);
  }
  if((!style&&diff>0)||credit<=pressure*diff)continue;
  rotate(q+1+a,q+1+b,q+1+c);
  for(int k=a;k<c;k++){
   int j=q[k+1];po[k+1]=po[k]+o[j];pp[k+1]=pp[k]+p[j];
   mask[k+1]=mask[k]^(1ULL<<j);
  }
  bill+=dc;val+=change;penalty+=diff;
  if(!penalty&&val>high+1e-12){
   high=val;memcpy(good,q+1,m*sizeof(int));
  }
 }
 if(high>0){
  auto out=s.p;
  for(int i=0;i<m;i++)out[L+i]=v[good[i]];
  considerRoute(s,out);
 }
}
static void pockets(State&s,RNG&rng,double stop){
 const int steps=atoi(envs("STEPS","32768")),style=atoi(envs("STYLE","1"));
 const double heat=atof(envs("HEAT",".19"));
 int count=0,ok=0;
 double base=s.F();
 while(elapsed()<stop){
  int m=min(N,26+rng.range(39)),l=rng.range(N-m+1);
  double f=s.F();
  pocket(s,rng,l,m,steps,stop,heat,style);
  ++count;ok+=s.F()>f;
 }
 fprintf(stderr,"%d %d %.7g\n",count,ok,exp(base)*100/U*expm1(s.F()-base));
}
