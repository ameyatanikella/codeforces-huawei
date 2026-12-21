// A draw of the anchor pair reserves a strip of third-cut trials.
// Empty strips return immediately. Pending trials are no longer applicable
// after the first successful change in the order.
struct Burst{
 struct Probe{Move m;double coin;};
 Probe a[32];
 int n=0;long epoch=-1;
 long pairs=0,visits=0,tests=0,skips=0,hits=0;
 double from=atof(envs("BEG",".18")),prop=atof(envs("PICK",".84")),allow=atof(envs("SCALE","1.8")),thin=atof(envs("THIN",".65"));
 int num=atoi(envs("STEPS","4")),all=atoi(envs("ALL","0")),method=atoi(envs("FLIP","0")),back=atoi(envs("BACK","0")),cool=atoi(envs("COOL","0"));
 bool draw(const State&s,RNG&r,Move&m,long accepted,double invT,double price,double pressure,double grant,double frac,double&carry){
  if(n&&epoch!=accepted){skips+=n;n=0;}
  if(!n){
   epoch=accepted;pairs++;
   auto h=r.next();
   int u=(uint64_t(uint32_t(h))*N)>>32;
   if(int(h>>56&15)<activeP&&na)u=active[((h>>16&65535)*na)>>16];
   else if(!(h&3)&&BADN)u=BADA[((h>>16&65535)*BADN)>>16];
   int entry=tableQ[u][(h>>35)&31],v=entry&65535;
   if(!(h>>48&3)&&recent.count>=4){
    v=recent.next[u][(h>>56)*recent.count>>8];if(v<0)return false;
    entry=v;
   }
   int i=s.pos[u]+1,j=s.pos[v];if(i==j||i==j+1)return false;
   bool side=(entry>>16)&&((h>>40)&3)?bool(entry>>17):bool(h>>42&1);
   int A=min(i,j),B=max(i,j);
   int x=i==N?N:s.p[i],y=j?s.p[j-1]:N;
   uint32_t e=junction[u][v],old=junction[u][x]+junction[y][v];
   ll po=s.PO[i],pp=s.PP[i],O2=s.PO[j]-po,P2=s.PP[j]-pp;
   double T=1./invT,sg=s.invQG*.001,price0=price*INV_B;
   bool wide=frac>=.63;
   for(int d=0;d<=all;d++,side=!side){
    if(WindowPenalty::distance(side?v:u,side?i-(i>j):j-(i<=j))>8)continue;
    int cnt=i<j?(side?N-j:i):i-j-1;if(!cnt)continue;
    int km=min(9,cnt),w=min(num,km);
    int gap=(h>>43&7)<3?min(km,side?coalFwd[v]:coalBwd[u]):1+int((h>>50)*min(6,km)>>14);
    int ix=side?j:i;int dir=side?1:-1;
    uint64_t rnd=r.next();
    for(int t=0;t<w;t++){
     visits++;
     int k=ix+dir*gap;
     if(method==1&&t)k=ix+dir*(1+int((rnd>>54)*(km)>>10));
     if(++gap>km)gap=1;
     int z=k?s.p[k-1]:N,q=k==N?N:s.p[k];
     uint32_t x0=junction[y][q],x1=junction[z][x],g=e+x0+x1,o=old+junction[z][q];
     int dg=int(g&524287)-int(o&524287),de=int(g>>19)-int(o>>19);
     ll c=(s.PO[k]-po)*P2-(s.PP[k]-pp)*O2;
     double coin=coins[rnd&4095]*T;int noise=rnd>>12&255;
     if((t&1)==0)rnd>>=25;else rnd=r.next();
     double v0=dg*sg-de*.000002-c*price0;
     if(v0+coin+pressure<=0){
      if(noise>=256*thin||frac<.15)continue;
      if(v0+coin*grant<=0){
       if(!wide||v0+coin*grant+1.5*scal<=0)continue;
       auto loss=[&](int i,int j,uint32_t e){
        return i==N||j==N?0.:res[i]+bid[j]-(e&524287)*sg+(e>>19)*.000002;
       };
       if(max({loss(u,v,e),loss(y,q,x0),loss(z,x,x1)})+v0+coin*grant<0)continue;
      }
     }
     auto&trial=a[n++];trial.coin=coin;auto&z0=trial.m;
     z0.a=min(A,k);z0.c=max(B,k)-1;z0.b=i+j+k-z0.a-z0.c-1;
     z0.dC=c;z0.dGi=dg;z0.dEi=de;
    }
   }
  }
  if(!n)return false;
  tests++;int i=back?r.range(n):n-1;auto&b=a[i];
  m=b.m;carry=b.coin;a[i]=a[--n];return true;
 }
};
