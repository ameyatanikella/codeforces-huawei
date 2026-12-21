// One equal-sized block is set aside. Its old slot becomes a vacancy.
// To fill it, take any other block from the route and move the vacancy
// to that block's former slot. Only a closed sequence can be accepted.
// The set-aside block lives in the vacancy for prefix accounting, but
// intermediate tests omit constraints involving it until the last step.
static int vacMode,vacRate;
static bool vacancy(State&s,WindowPenalty&w,RNG&r,double temp,double price,double pressure){
 int start=r.range(N);
 if(BADN&&r.range(4)<3)start=s.pos[BADA[r.range(BADN)]];
 int len=1+r.range((vacMode&1)?1:(vacMode&2)?3:5);
 if((vacMode&4)&&r.range(2))len=min(8,coalBwd[s.p[start]]);
 int x0=(r.range(2)?start+1-len:start+1);
 if(x0<1||x0+len>=N)return false;
 int pocket=s.p[x0],last=s.p[x0+len-1];
 double cp=price*INV_B;
 auto fee=[&](int a,int b){
  int bill=0;
  if(!w.freeAll)for(int h=0;h<len;++h){
   int u=s.p[a+h],d=w.distance(u,b+h);
   if(d>8)return w.forbidden;
   bill+=w.multiplier[u]*d;
  }
  return bill;
 };
 double purse=coins[r.next()&4095]*temp+pressure*fee(x0,x0);
 int x=x0,history[12],n=0;
 Move path[12];
 for(;n<((vacMode&8)?10:5);n++){
  history[n]=x;
  int l=s.p[x-1],h=s.p[x+len],dest=-1;
  ll o=s.PO[x+len]-s.PO[x],p=s.PP[x+len]-s.PP[x];
  uint32_t former=junction[l][pocket]+junction[last][h];
  int take=(vacMode&16)?12:6;
  double best=-scal*((vacMode&32)?.62:.26),book=0;
  Move choice;
  int z=r.range(2);
  for(int j=0;j<take*2;j++){
   int t=j/2,y;
   if((j^z)&1){
    if(t>=PREFN[l])continue;
    y=s.pos[PREF[24*l+t]&65535];
   }else{
    if(t>=nr[h])continue;
    y=s.pos[invQ[h][t]]+1-len;
   }
   if(!y||y<1||y+len>=N||abs(x-y)<=len)continue;
   int k=0;while(k<n&&abs(history[k]-y)>len)k++;
   if(k<n)continue;
   int shifted=fee(y,x);
   if(shifted==w.forbidden)continue;
   int a=s.p[y-1],b=s.p[y+len],u=s.p[y],v=s.p[y+len-1];
   auto A=junction[l][u]+junction[v][h],C=junction[a][pocket]+junction[last][b];
   auto f=A+C,d=former+junction[a][u]+junction[v][b];
   Move m;m.type=2;m.a=min(x,y);m.j=max(x,y);m.b=m.a+len;m.c=m.j+len-1;
   m.dGi=int(f&524287)-int(d&524287);m.dEi=int(f>>19)-int(d>>19);
   ll oy=s.PO[y+len]-s.PO[y],py=s.PP[y+len]-s.PP[y];
   m.dC=(s.PO[y]-s.PO[x])*(p-py)-(s.PP[y]-s.PP[x])*(o-oy);
   double value=purse+dlogqFast(s.G,s.invQG,.001*m.dGi)-cp*m.dC-.000002*m.dEi+pressure*(fee(y,y)-shifted);
   // Predict the value after matching the two still-free ends. Remove
   // the displacement bill of the parked block from this estimate.
   double credit=res[a]+bid[pocket]+res[last]+bid[b]-(C&524287)*.001*s.invQG+(C>>19)*.000002;
   ll charge=(s.PO[y]-s.PO[x0]+(x<y?oy-o:0))*p-(s.PP[y]-s.PP[x0]+(x<y?py-p:0))*o;
   double prospect=value+credit+cp*charge;
   int close=fee(x,y);
   bool pay=close!=w.forbidden&&value>pressure*close&&s.cost+m.dC<=B;
   if(!pay&&prospect<=best)continue;
   auto fits=[&](int src,int dst,bool final){
    for(int d=0;d<len;d++){
     int u=s.p[src+d];
     for(int v:pred[u]){
      int q=s.pos[v];
      if(unsigned(q-src)<unsigned(len))continue;
      if(unsigned(q-dst)<unsigned(len)){if(!final)continue;q=src;}
      if(q>=dst)return false;
     }
     for(int v:succ[u]){
      int q=s.pos[v];
      if(unsigned(q-src)<unsigned(len))continue;
      if(unsigned(q-dst)<unsigned(len)){if(!final)continue;q=src;}
      if(q<dst+len)return false;
     }
    }
    return true;
   };
   if(!fits(y,x,false))continue;
   if(pay&&fits(x,y,true)&&!tide.avoid(s,m,value-pressure*close)){
    applyMove(s,m);
    if(!w.freeAll){
     w.init(s);for(int k=0;k<N;k++)w.prefix[k+1]=w.prefix[k]+w.D[k];
     w.total=w.prefix[N];
    }
    return true;
   }
   if(prospect>best){choice=m;best=prospect;dest=y;book=value;}
  }
  if(dest<0)break;
  path[n]=choice;applyMove(s,choice);x=dest;purse=book;
 }
 while(n>0){
  Move m=path[--n];m.dC=-m.dC;m.dGi=-m.dGi;m.dEi=-m.dEi;
  applyMove(s,m);
 }
 return false;
}
