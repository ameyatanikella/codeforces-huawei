 int expansion=atoi(envs("EXTRA","1536")),freecount=atoi(envs("FREE","3")),source=atoi(envs("DONOR","2"));
 int span=atoi(envs("WIDTH","65")),preference=atoi(envs("PICK","1"));
 double noise=atof(envs("JITTER",".082")),variety=atof(envs("VARIETY",".0"));
 int16_t counts[505][505];
 int expose(const State&s,int r){
  if(!expansion||!n)return r;
  if(freecount>7||freecount<1||span<freecount||span>500)abort();
  int count=1<<freecount,limit=min(M,r+expansion);
  RNG rng(801985453ULL);
  double each=1./(.002+100*s.invQG);
  if(preference>=2)for(int j=0;j<n;j++)for(int x=1;x<N;x++)counts[p[j][x-1]][p[j][x]]++;
  auto adjusted=[&](int a,int b){
   if(a==N||b==N)return 0.;
   return (sv(a,b)*s.invQG-.002*rv(a,b)-res[a]-bid[b])*each;
  };
  while(r+count<=limit){
   int j=source==0?n:source==1?n-1-rng.range(max(1,n/8)):source==2?rng.range(n):source==3?n-1-rng.range(1+rng.range(n)):source==4?rng.range(r):(rng.range(2)?n:rng.range(n));
   int guide=rng.range(n),target[505];
   if(preference>=3)for(int x=0;x<N;x++)target[p[guide][x]]=x;
   auto row=p[j];
   for(int l=0,h;l<N;l=h){
    h=min(N,l+(l==0&&span<N?1+rng.range(span):span));
    if(h-l<=freecount){
     for(int b=0;b<count;b++)copy(row+l,row+h,p[r+b]+l);
     continue;
    }
    int top[8],q=0;
    double cost[8];
    for(int i=l;i<h;i++){
     int v=row[i],u=i?row[i-1]:N,w=i+1<N?row[i+1]:N;
     double offer=-noise*log(-log((rng.range(262144)+.5)/262144));
     if(preference){
      double gain=adjusted(u,w)-adjusted(u,v)-adjusted(v,w);
      if(preference==1||preference==2||preference==4)offer+=gain;
      if(preference==2||preference==5){
       double popular=((u<N?counts[u][v]:0)+(w<N?counts[v][w]:0))/(1.+n);
       double bridge=(u<N&&w<N?counts[u][w]:0)/(1.+n);
       offer+=.24*(bridge-popular);
      }
      if(preference==3||preference==4)offer+=.27*min(1.,double(abs(target[v]-i))/span*3);
      if(preference==6)offer+=adjusted(u,w);
      offer+=variety*log(1.+max(0,min(hi[v],h-1)-max(lo[v],l)));
     }
     if(q==freecount&&offer<=cost[q-1])continue;
     int z=min(q,freecount-1);
     while(z&&cost[z-1]<offer)top[z]=top[z-1],cost[z]=cost[z-1],--z;
     cost[z]=offer;top[z]=i;
     if(q<freecount)q++;
    }
    for(int a=1;a<q;a++){
     int w=top[a],b=a;
     while(b&&top[b-1]>w)top[b]=top[b-1],--b;
     top[b]=w;
    }
    shelves(row,p+r,l,h,top,q);
   }
   r+=count;
  }
  return r;
 }
