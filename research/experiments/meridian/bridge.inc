// Exchange X H Y -> Y H X. Cross the cuts bounding the starts of X,Y
// and independently cross the ends. The two exchanges can be chosen
// in either order. Keep a single weak arc provisional during repair.
static int bridgeMode,evalCount;
static double bridgeStart;
static bool bridge(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
 int u=r.range(N);
 if(BADN&&r.range(4)<2)u=BADA[r.range(BADN)];
 int x=s.pos[u]+1;
 if(x>=N)return false;
 int y;
 if(xc[u]&&(!(bridgeMode&1)||r.range(2)))y=s.pos[crossed[u][r.range(1+r.range(xc[u]))]];
 else if((bridgeMode&1)&&nr[s.p[x]]&&r.range(2))y=s.pos[invQ[s.p[x]][r.range(min(5,nr[s.p[x]]))]]+1;
 else y=s.pos[tableQ[u][r.range(32)]&65535];
 if(y<x)swap(x,y);
 if(!x||x+1>=y||y>=N)return false;
 double coin=coins[r.next()&4095]/invT;
 int a=s.p[x-1],b=s.p[y-1],e=s.p[x],f=s.p[y];
 unsigned fresh=junction[a][f]+junction[b][e],old=junction[a][e]+junction[b][f];
 double prepaid=relief.rebate[a][f]+relief.rebate[b][e]-relief.rebate[a][e]-relief.rebate[b][f];
 double slope=.001*s.invQG;
 auto gap=[&](int i,int j){
  if(i==N||j==N)return 0.;
  auto h=junction[i][j];
  return res[i]+bid[j]-(h&524287)*slope+(h>>19)*2.e-6;
 };
 double open=max(gap(a,f),gap(b,e));
 if(!(bridgeMode&16)&&int(fresh&524287)*slope-int(old&524287)*slope-(int(fresh>>19)-int(old>>19))*2.e-6+prepaid+coin<-.55*scal)return false;
 Move hold;
 double lim=-(bridgeMode&4?.28:.10)*scal,room=0;
 int df=0;
 int parity=r.range(2);
 for(int it=0;it<evalCount;it++){
  bool left=(it+parity)&1;
  int l=it/2+1,k=l;
  if(it>=6){
   if(it<10)l=1+((it-6)/2),k=3-l;
   else if(it<12)l=left?coalBwd[a]:coalFwd[e],k=left?coalBwd[b]:coalFwd[f];
   else l=1+r.range(6),k=r.range(3)?1+r.range(6):l;
  }
  int A=x-(left?l:0),C=y-(left?k:0),B0=A+l,D=C+k;
  if(A<0||B0>=C||D>N)continue;
  if(!w.freeAll&&(w.HIK[A]+D-B0>8||w.LOK[C]+C-A>8))continue;
  int i=left?A:B0,j=left?C:D;
  int o=i?s.p[i-1]:N,t=s.p[j-1],h=s.p[i],z=j<N?s.p[j]:N;
  unsigned g=fresh+junction[o][z]+junction[t][h],q=old+junction[o][h]+junction[t][z];
  Move m;m.type=2;m.a=A;m.b=B0;m.c=D-1;m.j=C;
  m.dGi=int(g&524287)-int(q&524287);m.dEi=int(g>>19)-int(q>>19);
  m.dC=(s.PO[D]-s.PO[B0])*(s.PP[C]-s.PP[A])-(s.PP[D]-s.PP[B0])*(s.PO[C]-s.PO[A]);
  double due=deltaF(s,m,1,price)+coin;
  if(relief.strength)due+=prepaid+relief.rebate[o][z]+relief.rebate[t][h]-relief.rebate[o][h]-relief.rebate[t][z];
  int before=w.before(m);
  if(due+pressure*before<min(0.,lim)-.7*scal)continue;
  double deposit=(bridgeMode&8)?0.:min(.67*scal,.81*max({open,gap(o,z),gap(t,h),0.}));
  if(due+pressure*before+deposit<=min(lim,0.))continue;
  int add=w.delta(s,m,before,[&](int p){return due-pressure*p+deposit<=min(lim,0.);});
  if(add==w.forbidden)continue;
  double gain=due-pressure*add;
  if(gain<=0&&gain+deposit<=lim)continue;
  if(!fourPrec(s,m))continue;
  if(gain>0){
   if(tide.avoid(s,m,gain))continue;
   turn(s,w,m,add);return true;
  }
  lim=gain+deposit;hold=m;room=due;df=add;
 }
 if(!hold.b||room-pressure*df<-.8*scal)return false;
 prevDepth=layers;
 return chainStep(s,w,hold,room,price,pressure,prevDepth);
}
