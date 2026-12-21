// Exchange disjoint pieces. Rank supports for both possible sides of
// a requested join. Equal lengths preserve the entire middle band.
struct Glide{
 int mode;
 bool attempt(const State&s,RNG&r,Move&m,double price){
  uint64_t bits=r.next();
  int u=r.range(N),v=-1;
  if(na&&!(bits&3))u=active[r.range(na)];
  else if(BADN&&(bits&7)==1)u=BADA[r.range(BADN)];
  int a=s.pos[u]+1;
  if((mode&4)&&recent.count>=4&&(bits&8)){
   int id=r.range(recent.count);
   v=recent.next[u][id];
   if(v<0||v==s.at(a))v=recent.next[u][recent.alternative(u,id,bits>>56)];
  }
  if(v<0){
   if((bits&48)&&xc[u])v=crossed[u][r.range(1+r.range(xc[u]))];
   else v=tableQ[u][(bits>>8)&31]&65535;
  }
  int c=s.pos[v];if(c<a)swap(a,c);
  if(c-a<2)return false;
  int x=a?s.p[a-1]:N,y=c?s.p[c-1]:N,z=a<N?s.p[a]:N,w=c<N?s.p[c]:N;
  uint32_t first=junction[x][w]+junction[y][z],old=junction[x][z]+junction[y][w];
  int n=mode&8?16:mode&16?3:7;
  double best=-1e99;
  bool side=bits&256;
  for(int it=0;it<n;it++){
   unsigned p=r.next();
   if(!(p&3))side=!side;
   int h=1+((p>>4)&3),k=1+((p>>12)&3);
   if(it<2)h=k=it+1;
   else if((p&768)==0){
    h=side?(a?coalBwd[x]:1):coalFwd[z];
    k=side?coalBwd[y]:c<N?coalFwd[w]:1;
   }else if(p&8)k=h;
   int A=a-(side?h:0),C=c-(side?k:0),D=C+k,H=A+h;
   if(A<0||H>=C||D>N)continue;
   int q=side?A:H,t=side?C:D;
   int a0=q?s.p[q-1]:N,b0=s.p[q],a1=s.p[t-1],b1=t==N?N:s.p[t];
   int gap=WindowPenalty::distance(s.p[A],D-h)+WindowPenalty::distance(s.p[C],A);
   if(gap>8)continue;
   uint32_t ge=first+junction[a0][b1]+junction[a1][b0],z0=old+junction[a0][b0]+junction[a1][b1];
   int dg=int(ge&524287)-int(z0&524287),dr=int(ge>>19)-int(z0>>19);
   ll cost=(s.PO[D]-s.PO[H])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[H])*(s.PO[C]-s.PO[A]);
   double val=dg*.001*s.invQG-dr*2e-6-cost*INV_B*price-scal*(.11*gap+.036*abs(h-k));
   if(mode&32){
    auto loss=[&](int x,int y){
     unsigned q=junction[x][y];
     return x==N||y==N?0.:res[x]+bid[y]-(q&524287)*.001*s.invQG+(q>>19)*2.e-6;
    };
    val+=.85*max({loss(a0,b1),loss(a1,b0),loss(x,w),loss(y,z)});
   }
   if(val>best)best=val,m.type=2,m.a=A,m.b=H,m.j=C,m.c=D-1,m.dC=cost,m.dGi=dg,m.dEi=dr;
  }
  return m.type==2;
 }
} glide;
