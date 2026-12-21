// Exchange two separated blocks while repairing a weak link. Reconnect
// the gap with the first crossed pair. Finish the second pair on the
// same side of both cuts. The middle block stays put for equal lengths.
struct Exchange{
 int mode=0,attempts=0,width=2,choices=3;
 void init(int m){
  mode=m;width=m&1?4:m&2?1:2;choices=m&4?6:3;
 }
 // An exchange can either close the chain or become the next open step.
 double search(const State&s,const WindowPenalty&w,int g,double room,double price,
               double pressure,int depth,double best,Move&move,double&remain,int&debt0){
  int u=s.p[g-1],v=s.p[g],one=min(PREFN[u],choices),two=min(nr[v],choices);
  int sideMax=mode&8?2:1;
  double ceiling=depth?pruneR*scal:0;
  double cut=depth?-extension-limitR*scal:0.;
  auto fee=[&](int x,int y){
   if(x==N||y==N)return 0.;
   uint32_t z=junction[x][y];
   return res[x]+bid[y]-(z&524287)*.001*s.invQG+.000002*(z>>19);
  };
  for(int t=0;t<one+two;t++){
   int h=t<one?s.pos[PREF[24*u+t]&65535]:1+s.pos[invQ[v][t-one]];
   int l=min(g,h),r=max(g,h);
   if(r-l<2)continue;
   int x=l?s.p[l-1]:N,y=s.p[l],z=s.p[r-1],d=r<N?s.p[r]:N;
   uint32_t base=junction[x][d]+junction[z][y],old=junction[x][y]+junction[z][d];
   double bonus=0;
   if(relief.strength)bonus=relief.rebate[x][d]+relief.rebate[z][y]-relief.rebate[x][y]-relief.rebate[z][d];
   double q=room+bonus+(int(base&524287)-int(old&524287))*.001*s.invQG-.000002*(int(base>>19)-int(old>>19));
   if(q+pressure*w.total<cut-.42*scal&&!(mode&16))continue;
   for(int dir:{1,-1}){
    for(int len=1;len<=width;len++)for(int other=0;other<sideMax;other++){
     int p=l+dir*len,k=r+dir*(other?len%width+1:len);
     if(p<0||k>N||p>=r||k<=l)continue;
     Move m;m.type=2;
     int a=m.a=min(l,p),b=m.b=max(l,p),c=m.j=min(r,k),e=max(r,k);m.c=e-1;
     if(!w.freeAll&&(w.HIK[a]+e-b>8||w.LOK[c]+c-a>8))continue;
     int A=p?s.p[p-1]:N,B=s.p[p],C=s.p[k-1],D=k<N?s.p[k]:N;
     auto plus=base+junction[A][D]+junction[C][B],minus=old+junction[A][B]+junction[C][D];
     m.dGi=int(plus&524287)-int(minus&524287);m.dEi=int(plus>>19)-int(minus>>19);
     m.dC=(s.PO[e]-s.PO[b])*(s.PP[c]-s.PP[a])-(s.PP[e]-s.PP[b])*(s.PO[c]-s.PO[a]);
     double value=room+bonus+m.dGi*.001*s.invQG-m.dC*price*INV_B-m.dEi*.000002;
     if(relief.strength)value+=relief.rebate[A][D]+relief.rebate[C][B]-relief.rebate[A][B]-relief.rebate[C][D];
     double gate=max(cut,best-ceiling);
     int was=w.before(m);
     if(value+pressure*was<=gate)continue;
     int diff=w.delta(s,m,was,[&](int cost){return value<=gate+pressure*cost;});
     if(diff==w.forbidden||value-pressure*diff<=gate)continue;
     value+=deltaF(s,m,1,price)-(m.dGi*.001*s.invQG-m.dC*price*INV_B-m.dEi*.000002);
     double gain=value-pressure*diff;
     if(gain<=gate)continue;
     bool close=gain>0;
     double rank=close?gain:gain+min(ceiling,weightR*max({fee(x,d),fee(z,y),fee(A,D),fee(C,B)}));
     if(!close&&rank<=best)continue;
     if((close&&tide.avoid(s,m,gain))||!fourPrec(s,m))continue;
     array<ll,3> key{s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi};
     int i=depth;while(i<=prevDepth&&oldKey[i]!=key)++i;
     if(i<=prevDepth)continue;
     move=m;remain=value;debt0=diff;best=rank;
     if(close)return 1.;
    }
   }
  }
  return 0.;
 }
} exchange0;
