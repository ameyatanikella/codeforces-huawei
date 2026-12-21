// Move a terminal block in front of an arbitrary suffix of the corridor.
// Simultaneously rotate any subdivision of the crossed jobs. Evaluate both
// directions with one recurrence, transposing links and the token product.
struct Shuttle{
 static constexpr int M=100,K=6,H=42;
 static constexpr double bad=-1e40;
 int width=atoi(envs("SHSPAN","42")),reach=atoi(envs("SHREACH","14")),bar=atoi(envs("SHBAR","4"));
 int block=atoi(envs("SHBLOCK","3")),orient=atoi(envs("SHORIENT","2")),bias=atoi(envs("SHBIAS","5"));
 int period=atoi(envs("SHPERIOD","8192"));
 double start=atof(envs("SHSTART",".27")),stop=atof(envs("SHSTOP",".965")),heat=atof(envs("SHHEAT",".32"));
 double dp[M][K+1],slope,noise;
 int follow[M][K+1],step[M][K+1],id[M+2],charge[H+K+1][M+1],answer[M];
 int z,n,off,dir,index,parts;
 bool rev;unsigned seed;
 ll aO[M+1],aP[M+1];
 int pos(int i)const{return off+i*dir;}
 double arc(int i,int j)const{
  int u=id[i+1],v=id[j+1];
  unsigned e=rev?junction[v][u]:junction[u][v];
  return (e&524287)*slope-(e>>19)*.000002;
 }
 double enter(int i,int j)const{
  if(i+1==j)return 0.;
  return arc(i,j)-arc(j-1,j)+Pivot::jitter(noise,seed,id[i+1],id[j+1]);
 }
 ll cross(int a,int b,int c)const{
  return (aO[c]-aO[b])*(aP[b]-aP[a])-(aP[c]-aP[b])*(aO[b]-aO[a]);
 }
 double solve(const State&s,const WindowPenalty&w,int l,int r,bool flip,int p,double price,double pressure,double temp,unsigned key){
  n=r-l;z=n-p;rev=flip;off=rev?r-1:l;dir=rev?-1:1;index=-1;parts=0;
  slope=s.invQG*.001;noise=temp;seed=key;
  aO[0]=aP[0]=0;
  for(int i=-1;i<=n;i++){
   int k=pos(i),u=id[i+1]=(k<0||k>=N)?N:s.p[k];
   if(i>=0&&i<n){
    aO[i+1]=aO[i]+(rev?PIN[u]:O[u]);aP[i+1]=aP[i]+(rev?O[u]:PIN[u]);
   }
  }
  int first=0,last=z-1;
  for(int i=z;i<n;i++){
   int u=id[i+1],a=pos(i);
   first=max(first,z+(rev?a-hi[u]:lo[u]-a)-8);
   last=min(last,z+(rev?a-lo[u]:hi[u]-a)+8);
   for(int v:(rev?succ[u]:pred[u])){
    int k=(s.pos[v]-off)*dir;
    if(k<z)first=max(first,k+1);
   }
  }
  if(first>last)return bad;
  auto cost=[&](int i,int d){
   int u=id[i+1],k=WindowPenalty::distance(u,pos(i+d));
   return k>8?w.forbidden:k*w.multiplier[u];
  };
  for(int d=-bar;d<=reach;d++){
   int *a=charge[d+K];a[first]=0;
   for(int i=first;i<z;i++)a[i+1]=a[i]+cost(i,d+p);
  }
  double best=bad,rate=price*INV_B;
  int next=-1,limit=w.forbidden;
  dp[z][0]=0;
  for(int i=z-1;i>=first;i--){
   // dp[i][x] excludes the incoming link to original position i+x.
   for(int x=0;x<=min(bar,z-i-1);x++){
    int j=i+x,edge=x?j-1:i;
    int end=min(z,j+(x?reach:1));
    for(int t=i;t<j;t++)for(int v:(rev?pred[id[t+1]]:succ[id[t+1]])){
     int k=(s.pos[v]-off)*dir;
     if(k>=j)end=min(end,k);
    }
    double &val=dp[i][x];val=bad;
    for(int c=j+1;c<=end;c++){
     int y=c-j;
     int bill=charge[K-x][c]-charge[K-x][j];
     if(bill>=limit)break;
     bill+=charge[K+y][j]-charge[K+y][i];
     if(bill>=limit)continue;
     double base=-bill*pressure;
     if(x)base+=enter(c-1,i)-rate*cross(i,j,c);
     int cap=c<z?min(bar,z-c-1):0;
     for(int b=0;b<=cap;b++){
      double q=base+dp[c][b]+enter(edge,c==z?n:c+b);
      if(q>val)val=q,step[i][x]=c,follow[i][x]=b;
     }
    }
   }
   if(i>last)continue;
   int bill=0;
   for(int t=z;t<n;t++)bill+=cost(t,i-z);
   if(bill>=limit)continue;
   Move m;m.a=min(pos(i),pos(n-1));m.c=max(pos(i),pos(n-1));
   double u=pressure*(w.before(m)-bill)-rate*cross(i,z,n);
   if(p)u+=enter(i-1,z);
   for(int x=0;x<=min(bar,z-i-1);x++){
    double q=u+dp[i][x]+enter(p?n-1:i-1,i+x);
    if(q>best)best=q,index=i,next=x;
   }
  }
  if(best>bad/2){
   int t=index;
   for(int i=z;i<n;i++)answer[t++]=id[i+1];
   for(int i=index;i<z;){
    int j=i+next,c=step[i][next];
    parts+=next>0;
    for(int a=j;a<c;a++)answer[t++]=id[a+1];
    for(int a=i;a<j;a++)answer[t++]=id[a+1];
    next=follow[i][next];i=c;
   }
  }
  return best;
 }
 bool apply(State&s,WindowPenalty&w,double price,double pressure,double coin){
  Move m;m.a=min(pos(index),pos(n-1));m.c=max(pos(index),pos(n-1));
  ll o=s.PO[m.a];int diff=-w.before(m);
  int u=m.a?s.p[m.a-1]:N;
  for(int k=m.a;k<=m.c+1;k++){
   int v=k>m.c?(k==N?N:s.p[k]):answer[(k-off)*dir];
   unsigned h=junction[u][v],g=junction[k?s.p[k-1]:N][k==N?N:s.p[k]];
   m.dGi+=int(h&524287)-int(g&524287);m.dEi+=int(h>>19)-int(g>>19);
   if(k>m.c)break;
   m.dC+=o*PIN[v]-s.PO[k]*PIN[s.p[k]];o+=O[v];u=v;
   diff+=w.multiplier[v]*WindowPenalty::distance(v,k);
  }
  if(deltaF(s,m,1,price)+coin<=pressure*diff)return false;
  for(int k=index;k<n;k++)s.p[pos(k)]=answer[k];
  s.rebuild(m.a,m.c);s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,diff);if(!w.total)offerBest(s);
  return true;
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double temp){
  bool side=orient==2?r.range(2):orient;
  int p=block?1+r.range(block):0;
  int t=r.range(N);
  if(BADN&&r.range(8)<bias)t=s.pos[BADA[r.range(BADN)]]+int(side);
  int size=min(N,width/2+r.range(width+1));
  int l=clamp(side?t:t+1-size,0,N-size);
  if(size<p+1)return false;
  if(solve(s,w,l,l+size,side,p,price,pressure,heat*temp,r.next())<bad/2)return false;
  return (p||parts)&&apply(s,w,price,pressure,temp*coins[r.next()&4095]);
 }
} shuttle;
