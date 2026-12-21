// Eject a block to make room for a replacement of arbitrary length.
// The ejected block stays in the open slot for cost accounting. Charge
// its exact window bill in the stored state and remove that bill when
// ranking another extension. Its constraints must hold on closing.
static int vacMode,vacRate;
static bool vacancy(State&s,WindowPenalty&w,RNG&r,double temp,double price,double pressure){
 int a=r.range(N);
 if(BADN&&r.range(4)<3)a=s.pos[BADA[r.range(BADN)]];
 int len=(vacMode&1)?1:1+r.range(4);
 if((vacMode&4)&&r.range(2))len=min(7,coalBwd[s.p[a]]);
 int anchor=a+1-(r.range(2)?len:0);
 if(anchor<1||anchor+len>=N)return false;
 int pocket=s.p[anchor],last=s.p[anchor+len-1];
 const ll oldBill=s.cost,oldG=s.Gi,oldE=s.Ei;
 double cp=price*INV_B;
 auto turnOver=[&](const Move&m,int d){
  applyMove(s,m);w.update(s,m,d);
 };
 double room=coins[r.next()&4095]*temp;
 int x=anchor,n=0,history[12],changes[12];
 Move path[12];
 for(;n<((vacMode&8)?9:5);n++){
  int l=s.p[x-1],h=s.p[x+len];
  ll o=s.PO[x+len]-s.PO[x],p=s.PP[x+len]-s.PP[x];
  uint32_t former=junction[l][pocket]+junction[last][h];
  int take=(vacMode&16)?10:5;
  double best=-scal*((vacMode&32)?.52:.22),book=0;
  Move choice;
  int z=r.range(2),base=0,delta=0;
  for(int j=0;j<take*2;j++){
   int t=j/2,y0;
   bool left=(j^z)&1;
   if(left){
    if(t>=PREFN[l])continue;
    y0=s.pos[PREF[24*l+t]&65535];
   }else{
    if(t>=nr[h])continue;
    y0=s.pos[invQ[h][t]]+1;
   }
   int lim=(vacMode&2)?6:3;
   for(int c=1;c<=lim+1;c++){
    int mlen=c;
    if(c>lim){
     if(!y0||y0>=N)continue;
     mlen=left?coalFwd[s.p[y0]]:coalBwd[s.p[y0-1]];
     if(mlen<=lim||mlen>10)continue;
    }
    int y=left?y0:y0-mlen;
    if(y<=0||y+mlen>=N||!(y+mlen<x||x+len<y))continue;
    int k=0;
    while(k<n&&unsigned(s.pos[history[k]]-y+1)>unsigned(mlen+1))k++;
    if(k<n)continue;
    int toX=y+(x<y?mlen-len:0),toY=x+(y<x?len-mlen:0);
    if(w.distance(s.p[y],toY)>8||w.distance(s.p[y+mlen-1],toY+mlen-1)>8)continue;
    int b0=s.p[y-1],b1=s.p[y+mlen],u=s.p[y],v=s.p[y+mlen-1];
    unsigned fresh=junction[l][u]+junction[v][h],C=junction[b0][pocket]+junction[last][b1];
    unsigned f=fresh+C,d=former+junction[b0][u]+junction[v][b1];
    Move m;
    int A=m.a=min(x,y),C0=m.j=max(x,y),H=m.b=A+(x<y?len:mlen),D=C0+(x<y?mlen:len);
    m.type=2;m.c=D-1;
    m.dGi=int(f&524287)-int(d&524287);m.dEi=int(f>>19)-int(d>>19);
    m.dC=(s.PO[D]-s.PO[H])*(s.PP[C0]-s.PP[A])-(s.PP[D]-s.PP[H])*(s.PO[C0]-s.PO[A]);
    double value=room+dlogqFast(s.G,s.invQG,.001*m.dGi)-cp*m.dC-.000002*m.dEi;
    double credit=res[b0]+bid[pocket]+res[last]+bid[b1]-(C&524287)*.001*s.invQG+(C>>19)*.000002;
    ll charge=(s.PO[y]-s.PO[anchor])*p-(s.PP[y]-s.PP[anchor])*o;
    double refund=credit+cp*charge;
    int diff=-w.before(m);
    auto reject=[&](int q){return value-pressure*q<=min(0.,best-refund);};
    if(reject(diff))continue;
    if(!w.freeAll){
     if(!w.run(y,y+mlen-1,toY-y,diff,reject)||
        !w.run(H,C0-1,D-C0-H+A,diff,reject))continue;
    }
    double prospect=value-pressure*diff+refund;
    int extra=0,far=0;
    if(!w.freeAll)for(int j=0;j<len;j++){
     int v=s.p[x+j],e=w.distance(v,toX+j);
     extra+=e*w.multiplier[v];far=max(far,e);
    }
    diff+=extra;value-=pressure*diff;
    bool pay=far<=8&&value>0&&s.cost+m.dC<=B;
    if(!pay&&prospect<=best)continue;
    auto fits=[&](int src,int ns,int dst,int nd,bool end){
     for(int i=0;i<ns;i++){
      int v=s.p[src+i];
      for(int u:pred[v]){
       int q=s.pos[u];
       if(unsigned(q-src)<unsigned(ns))continue;
       if(unsigned(q-dst)<unsigned(nd)){if(!end)continue;q=src;}
       if(q>=dst)return false;
      }
      for(int u:succ[v]){
       int q=s.pos[u];
       if(unsigned(q-src)<unsigned(ns))continue;
       if(unsigned(q-dst)<unsigned(nd)){if(!end)continue;q=src;}
       if(q<dst+nd)return false;
      }
     }
     return true;
    };
    if(!fits(y,mlen,x,len,false))continue;
    if(pay&&fits(x,len,y,mlen,true)&&!tide.avoid(s,m,value)&&
       (s.cost+m.dC!=oldBill||s.Gi+m.dGi!=oldG||s.Ei+m.dEi!=oldE)){
     turnOver(m,diff);return true;
    }
    if(prospect>best)choice=m,best=prospect,book=value,base=u,delta=diff;
   }
  }
  if(!choice.b)break;
  history[n]=base;changes[n]=delta;path[n]=choice;
  turnOver(choice,delta);x=s.pos[pocket];room=book;
 }
 while(n>0){
  Move m=path[--n];m.dC=-m.dC;m.dGi=-m.dGi;m.dEi=-m.dEi;
  int q=m.a+m.c+1;m.b=q-m.b;m.j=q-m.j;swap(m.b,m.j);
  turnOver(m,-changes[n]);
 }
 return false;
}
