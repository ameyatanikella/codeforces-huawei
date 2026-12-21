// Build a cycle in the matching between outgoing and incoming links.
// A partial matching may contain subtours. Visit the resulting segments
// before accepting a completion. No partial matching enters the state.
struct ExchangeRing{
 int mode=0,every=0,maxCuts=0;
 void init(int m){mode=m;every=m&1?32:m&2?256:96;maxCuts=m&4?6:10;}
 bool step(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  int cuts[14],first=r.range(N);
  if(BADN&&r.range(4)!=0)first=BADA[r.range(BADN)];
  int g0=cuts[0]=s.pos[first]+1;
  if(g0==N)return false;
  int firstIn=s.p[g0];
  int dg=0,de=0;
  double coin=coins[r.next()&4095]/invT;
  double beta=s.invQG*.001;
  double unit=price*INV_B;
  double margin=coin+pressure*w.total;
  int ref=recent.count?r.range(recent.count):-1;
  int count=1;
  auto x=[&](int k){return s.p[k-1];};
  auto y=[&](int k){return s.p[k];};
  auto unused=[&](int k){
   if(k<=0||k>=N)return false;
   for(int j=0;j<count;j++)if(cuts[j]==k)return false;
   return true;
  };
  auto close=[&](int k){
   if(!unused(k))return false;
   int u=x(cuts[count-1]),v=y(k),p=x(k);
   if(u==v||p==firstIn)return false;
   uint32_t plus=junction[u][v]+junction[p][firstIn],minus=junction[p][v]+junction[u][y(cuts[count-1])];
   int gg=dg+int(plus&524287)-int(minus&524287),ee=de+int(plus>>19)-int(minus>>19);
   double raw=margin+gg*beta-.000002*ee;
   if(raw<-scal*(mode&8?1.2:.33))return false;
   int n=count+1,id[14],next[14],start[14],end[14],place[14];
   cuts[count]=k;
   for(int a=0;a<n;a++){
    int t=a;
    while(t&&cuts[id[t-1]]>cuts[a])id[t]=id[t-1],--t;
    id[t]=a;
   }
   for(int j=0;j<n-1;j++)next[id[j]]=id[j+1];
   next[id[n-1]]=-1;
   int l=cuts[id[0]],h=cuts[id[n-1]],pos=l,e=id[0];
   ll prefix=s.PO[l],cost=0;
   for(int j=0;j<n-1;j++){
    int b=e==count?0:e+1;e=next[b];if(e<0)return false;
    int a=start[j]=cuts[b],d=end[j]=cuts[e];
    if(!w.freeAll&&(w.distance(s.p[a],pos)>8||w.distance(s.p[d-1],pos+d-a-1)>8))return false;
    cost+=(prefix-s.PO[a])*(s.PP[d]-s.PP[a]);
    prefix+=s.PO[d]-s.PO[a];
    place[j]=pos;pos+=d-a;
   }
   if(pos!=h||raw<=unit*cost||s.cost+cost>B)return false;
   double value=coin+dlogqFast(s.G,s.invQG,gg*.001)-.000002*ee-cost*unit;
   int old=w.total?w.prefix[h]-w.prefix[l]:0;
   if(value+pressure*old<=0)return false;
   int z=0,newpos[505],seq[505];
   for(int j=0;j<n-1;j++){
    int dest=place[j];
    for(int i=start[j];i<end[j];i++,dest++){
     int t=seq[dest]=s.p[i];newpos[t]=dest;
     if(!w.freeAll){
      int b=w.distance(t,dest);if(b>8)return false;
      z+=w.multiplier[t]*b;
     }
    }
    if(value<=pressure*(z-old))return false;
   }
   for(int j=l;j<h;j++)for(int b:pred[seq[j]]){
    if(s.pos[b]>=l&&newpos[b]>=j)return false;
   }
   Move m;m.dC=cost;m.dGi=gg;m.dEi=ee;
   if(tide.avoid(s,m,value-pressure*(z-old)))return false;
   copy(seq+l,seq+h,s.p.begin()+l);
   s.rebuild(l,h-1);s.cost+=cost;s.Gi+=gg;s.Ei+=ee;s.syncGE();
   if(!w.freeAll){
    w.init(s);for(int j=0;j<N;j++)w.prefix[j+1]=w.prefix[j]+w.D[j];
    w.total=w.prefix[N];
   }
   tide.record(s);
   if(!w.total)offerBest(s);
   return true;
  };
  for(;count<=maxCuts;count++){
   int a=cuts[count-1],u=x(a);
   if(!(count&1)){
    int off=r.range(count);
    for(int t=0;t<(mode&16?2*count:4);t++){
     int h=cuts[(off+t/2)%count];
     int b=1;
     if(t>=2&&r.range(2))b+=r.range(5);
     if(close(h+(t&1?b:-b)))return true;
    }
    if(count==maxCuts)break;
   }
   double best=-1e10;int arg=-1;
   for(int j=0;j<(mode&32?11:6);j++){
    bool hist=ref>=0&&j<2;
    int dest=hist?recent.next[u][j?ref:r.range(recent.count)]:j<PREFN[u]?PREF[24*u+(j-(ref>=0?2:0))]&65535:-1;
    if(dest<0||dest==u)continue;
    int k=s.pos[dest];
    if(!unused(k))continue;
    int p=x(k);
    auto e=junction[u][dest],q=junction[p][dest];
    double f=(int(e&524287)-int(q&524287))*beta-.000002*(int(e>>19)-int(q>>19))+res[p];
    f+=(hist?(mode&64?.45:.1):0)*scal+shock[r.next()&65535]*(mode&128?.12:.044)*scal;
    if(mode&256)f-=.12*scal*abs(a-k)/N;
    if(f>best)arg=k,best=f;
   }
   if(arg<0)break;
   if(!(count&1)&&close(arg))return true;
   cuts[count]=arg;
   auto f=junction[u][y(arg)],q=junction[u][y(a)];
   dg+=int(f&524287)-int(q&524287);de+=int(f>>19)-int(q>>19);
   if(dg*beta-de*2.e-6<-scal*(mode&8?1.5:.78))break;
  }
  return false;
 }
} ring0;
