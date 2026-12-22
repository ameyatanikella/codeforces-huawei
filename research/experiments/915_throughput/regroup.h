// Lift out up to 8 related blocks and put them all back at once: an exact sweep over (kept pieces passed, blocks placed, last block),
// drawn from the Boltzmann weights, so every joint arrangement of the blocks over the offered gaps competes.
struct Regroup{
 static constexpr int X=8,Y=48;
 alignas(32) float Z[Y+2][1<<X][8],LM[8][8],LT[8][8],LB[Y+2][8],LE[Y+2][8],C1[Y+2][8],C2[1<<X][8],CB[1<<X];
 float ZB[Y+2][1<<X],BB[Y+2],ex[512];
 int A[8],En[8],m,nb,LS[1<<X],PM[8],J0[8],J1[8],wl[8],wh[8],kind[Y+12],sb[Y+2],Lb[Y+2],hb[Y+2],tb[Y+2],low[Y+2],pen[1024];
 ll OS[1<<X],Om[8],Pm[8],Ob[Y+2],Pb[Y+2],OB[Y+2];int L0b[Y+2];ll O0b[Y+2];
 uint64_t bits[9];
 long calls=0,moved=0,tried=0,sizes=0;double won=0,spent=0;
 static VF vexp(VF x){x=x>60.f?VF{}+60.f:x;x=x<-80.f?VF{}-80.f:x;VF t=x*1.44269504f;VI n=__builtin_convertvector(t+200.5f,VI)-200;VF r=(t-__builtin_convertvector(n,VF))*.693147181f;
  VF p=1+r*(1+r*(.5f+r*(.166666667f+r*(.0416666667f+r*(.00833333333f+r*.00138888889f)))));return p*(VF)((n+127)<<23);}
 void cut(int k){bits[k>>6]|=1ull<<(k&63);}
 int rank(int p)const{int c=0,q=p>>6;for(int i=0;i<q;i++)c+=__builtin_popcountll(bits[i]);return c+__builtin_popcountll(bits[q]&(~0ull>>(63-(p&63))));}
 bool freeAt(int a,int e)const{if(a<0||e>N)return false;for(int i=0;i<m;i++)if(a<En[i]&&A[i]<e)return false;return true;}
 bool inside(int k)const{for(int i=0;i<m;i++)if(k>A[i]&&k<En[i])return true;return false;}
 bool run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,int M,int G,int LONG){
  ++calls;m=0;
  int u=BADN&&r.range(2)?BADA[r.range(BADN)]:r.range(N);
  auto add=[&](int v,bool head){
   int len=r.range(8)<LONG?min(12,head?coalFwd[v]:coalBwd[v]):1,q=s.pos[v];
   for(;;len=1){int a=head?q:q-len+1;if(freeAt(a,a+len)){A[m]=a;En[m]=a+len;m++;return true;}if(len==1)return false;}
  };
  add(u,r.range(2));
  for(int t=0;t<3*M&&m<M;t++){
   int l=r.range(m);bool fwd=r.range(2);int v;
   if(fwd)v=tableQ[s.p[En[l]-1]][r.range(32)]&65535;else{int h=s.p[A[l]];if(!nr[h])continue;v=invQ[h][r.range(min(nr[h],6))];}
   add(v,fwd);
  }
  memset(bits,0,sizeof bits);
  for(int i=0;i<m;i++)cut(A[i]),cut(En[i]);
  int room=Y-2*m;
  for(int i=0;i<m;i++)for(int g=0;g<G&&room>0;g++){
   int k=s.pos[tableQ[s.p[En[i]-1]][r.range(32)]&65535];if(!inside(k))cut(k),--room;
   int h=s.p[A[i]];if(nr[h]){k=s.pos[invQ[h][r.range(min(nr[h],6))]]+1;if(!inside(k))cut(k),--room;}
  }
  // items in route order
  int cuts[Y+12],n=0;for(int q=0;q<=N>>6;q++)for(uint64_t b=bits[q];b;b&=b-1)cuts[n++]=64*q+__builtin_ctzll(b);
  const int F0=cuts[0],F1=cuts[n-1],full=(1<<m)-1;
  nb=0;int l0=0;ll o0=0,oo=s.PO[F0];int ll_=F0;
  for(int i=0;i+1<n;i++){int x=-1;for(int q=0;q<m;q++)if(A[q]==cuts[i])x=q;
   if(x>=0){kind[i]=x;Om[x]=s.PO[En[x]]-s.PO[A[x]];Pm[x]=s.PP[En[x]]-s.PP[A[x]];l0+=En[x]-A[x];o0+=Om[x];continue;}
   int a=cuts[i],e=cuts[i+1];kind[i]=~nb;sb[nb]=a;Lb[nb]=e-a;hb[nb]=s.p[a];tb[nb]=s.p[e-1];Ob[nb]=s.PO[e]-s.PO[a];Pb[nb]=s.PP[e]-s.PP[a];
   L0b[nb]=l0;O0b[nb]=o0;OB[nb]=oo;low[nb]=ll_;oo+=Ob[nb];ll_+=e-a;nb++;}
  OB[nb]=oo;low[nb]=ll_;
  sizes+=nb;
  // order limits
  for(int x=0;x<m;x++)PM[x]=0,J0[x]=0,J1[x]=nb;
  for(int x=0;x<m;x++)for(int k=A[x];k<En[x];k++){int v=s.p[k];
   for(int z:pred[v]){int p=s.pos[z];if(p<F0||(p>=A[x]&&p<En[x]))continue;int t=kind[rank(p)-1];if(t>=0)PM[x]|=1<<t;else J0[x]=max(J0[x],~t+1);}
   for(int z:succ[v]){int p=s.pos[z];if(p>=F1||(p>=A[x]&&p<En[x]))continue;int t=kind[rank(p)-1];if(t>=0)PM[t]|=1<<x;else J1[x]=min(J1[x],~t);}
  }
  // position limits of a block, by its start
  const bool win=!w.freeAll;
  if(win)for(int x=0;x<m;x++){wl[x]=0;wh[x]=N;for(int k=A[x],i=0;k<En[x];k++,i++){int v=s.p[k];wl[x]=max(wl[x],lo[v]-i);wh[x]=min(wh[x],hi[v]-i);}}
  const float it=invT,sl=.001*s.invQG*invT,rl=2e-6*invT,ci=price*INV_B*invT,pc=pressure*invT;
  if(win&&pc!=lastP){lastP=pc;for(int i=0;i<512;i++)ex[i]=exp(-pc*i);}
  (void)it;
  // link weights relative to what each tail has now
  int H[8],Tl[8];float ref[8];for(int x=0;x<m;x++)H[x]=s.p[A[x]],Tl[x]=s.p[En[x]-1];
  auto val=[&](unsigned q)AL{return float(int(q&524287))*sl-float(int(q>>19))*rl;};
  auto next=[&](int k){return k+1<N?s.p[k+1]:N;};
  const int ph=F0?s.p[F0-1]:N,sh=F1<N?s.p[F1]:N;
  for(int x=0;x<m;x++){const uint32_t*J=junction[Tl[x]];ref[x]=val(J[next(En[x]-1)]);alignas(32) float t[8]={};for(int y=0;y<m;y++)t[y]=val(J[H[y]])-ref[x];*(VF*)LM[x]=vexp(*(VF*)t);for(int y=m;y<8;y++)LM[x][y]=0;
   for(int j=0;j<nb;j++)LE[j][x]=val(J[hb[j]])-ref[x];LE[nb][x]=val(J[sh])-ref[x];}
  for(int j=0;j<=nb;j++){for(int x=m;x<8;x++)LE[j][x]=-99;*(VF*)LE[j]=vexp(*(VF*)LE[j]);for(int x=m;x<8;x++)LE[j][x]=0;}
  for(int x=0;x<8;x++)for(int y=0;y<8;y++)LT[y][x]=x<m?LM[x][y]:0;
  float bt[Y+10];
  for(int j=0;j<=nb;j++){int t=j?tb[j-1]:ph,nx=j?next(sb[j-1]+Lb[j-1]-1):F0<N?s.p[F0]:N;const uint32_t*J=junction[t];float f=val(J[nx]);alignas(32) float q[8]={};for(int y=0;y<m;y++)q[y]=val(J[H[y]])-f;*(VF*)LB[j]=vexp(*(VF*)q);for(int y=m;y<8;y++)LB[j][y]=0;
   bt[j]=val(J[j<nb?hb[j]:sh])-f;}
  for(int j=0;j<=nb;j+=8){VF q;memcpy(&q,bt+j,32);q=vexp(q);memcpy(bt+j,&q,32);}
  for(int j=0;j<=nb;j++)BB[j]=bt[j];
  // token costs
  OS[0]=0;LS[0]=0;for(int S=1;S<=full;S++){int x=__builtin_ctz(S);OS[S]=OS[S&(S-1)]+Om[x];LS[S]=LS[S&(S-1)]+En[x]-A[x];}
  for(int S=0;S<=full;S++){alignas(32) float t[8]={};for(int x=0;x<m;x++)t[x]=-ci*float(Pm[x])*float(OS[S]);*(VF*)C2[S]=vexp(*(VF*)t);}
  for(int j=0;j<=nb;j++){alignas(32) float t[8]={};for(int x=0;x<m;x++)t[x]=-ci*float(Pm[x])*float(OB[j]-s.PO[A[x]]);*(VF*)C1[j]=vexp(*(VF*)t);}
  auto blockPen=[&](int x,int q)->float{
   if(q>=wl[x]&&q<=wh[x])return 1;int z=0;for(int k=A[x];k<En[x];k++,q++){int d=WindowPenalty::distance(s.p[k],q);if(d>8)return 0;z+=d*w.weight[k];}
   return z<512?ex[z]:0;};
  auto pieceBase=[&](int j){return w.total?w.prefix[sb[j]+Lb[j]]-w.prefix[sb[j]]:0;};
  auto piecePen=[&](int j,int d)->float{
   static const VH id={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};VH sum{},bad{};const short sh_=d;int i=sb[j],to=i+Lb[j];
   for(;i<to;i+=16){VH a,b,c;memcpy(&a,w.LOK+i,32);memcpy(&b,w.HIK+i,32);memcpy(&c,w.weight+i,32);a-=sh_;b+=sh_;VH q=a>b?a:b;q=q>0?q:(VH){};if(i+16>to)q&=id<short(to-i);bad|=q>8;sum+=q*c;}
   if(!none(bad))return 0;int z=0;for(int k=0;k<16;k++)z+=sum[k];return z<512?ex[z]:0;};
  // forward
  memset(ZB[0],0,sizeof(float)*(full+1));ZB[0][0]=1;
  for(int j=0;j<=nb;j++){
   memset(Z[j],0,32*(full+1));if(j<nb)memset(ZB[j+1],0,sizeof(float)*(full+1));
   unsigned al=0,need=0;for(int x=0;x<m;x++){if(J0[x]<=j&&j<=J1[x])al|=1u<<x;if(J1[x]<=j)need|=1u<<x;}
   const VF lb=*(VF*)LB[j],c1=*(VF*)C1[j],le=*(VF*)LE[j];float seen[128];int tag=0;(void)tag;
   if(j<nb){if(win)for(int i=0;i<=LS[full];i++)seen[i]=-1;
    alignas(32) float t[1<<X];const float f=-ci*float(Pb[j]);for(int S=0;S<=full;S++)t[S]=f*float(OS[S]-O0b[j]);for(int S=0;S<=full;S+=8)*(VF*)(CB+S)=vexp(*(VF*)(t+S));}
   for(int S=0;S<=full;S++){
    const float g=ZB[j][S];const VF v=*(VF*)Z[j][S];
    float any=g;{VF a=v;any+=a[0]+a[1]+a[2]+a[3]+a[4]+a[5]+a[6]+a[7];}if(any<cutoff)continue;
    ++states;unsigned can=al&~S;
    if(can){
     VF o=lb*g;for(unsigned q=S;q;q&=q-1){int l=__builtin_ctz(q);o+=v[l]**(VF*)LM[l];}
     o*=c1**(VF*)C2[S];const int q0=low[j]+LS[S];
     for(;can;can&=can-1){int x=__builtin_ctz(can);if(PM[x]&~S)continue;float f=o[x];if(f<1e-30f)continue;if(win)f*=blockPen(x,q0);Z[j][S|1<<x][x]=f;}
    }
    if(j<nb&&!(need&~S)){
     VF a=v*le;float z=g*BB[j]+a[0]+a[1]+a[2]+a[3]+a[4]+a[5]+a[6]+a[7];z*=CB[S];
     if(z>1e-30f){if(win){float&f=seen[LS[S]];if(f<0)f=piecePen(j,LS[S]-L0b[j]);z*=f;}ZB[j+1][S]=z;}
    }
   }
  }
  // draw one arrangement, last item first
  int seq[Y+10],k=0,S=full,j=nb;VF le=*(VF*)LE[nb];float bb=BB[nb];
  for(;;){
   VF a=*(VF*)Z[j][S]*le;float g=ZB[j][S]*bb,z=g;for(int x=0;x<m;x++)z+=a[x];
   if(!(z>0)||z>1e37f)return false;
   float q=r.uni()*z-g;int x=-1;if(q>=0){for(x=0;x<m-1;x++){q-=a[x];if(q<0)break;}while(x>=0&&a[x]==0)--x;}
   if(x<0){if(!j){if(S)return false;break;}seq[k++]=~--j;le=*(VF*)LE[j];bb=BB[j];}
   else{seq[k++]=x;S&=~(1<<x);le=*(VF*)LT[x];bb=LB[j][x];}
  }
  if(k!=n-1)return false;
  bool same=true;for(int i=0;i<k;i++)same&=seq[k-1-i]==kind[i];
  if(same)return false;
  ++tried;
  // apply exactly
  static int np[512];int c=0,last=ph;ll dC=0,o=s.PO[F0];int dG=0,dE=0;
  auto link=[&](int x,int y,int g){unsigned q=junction[x][y];dG+=g*int(q&524287);dE+=g*int(q>>19);};
  for(int i=k-1;i>=0;i--){int t=seq[i],a,e;if(t>=0)a=A[t],e=En[t];else t=~t,a=sb[t],e=a+Lb[t];
   link(last,s.p[a],1);link(a?s.p[a-1]:N,s.p[a],-1);last=s.p[e-1];ll P=s.PP[e]-s.PP[a];dC+=P*(o-s.PO[a]);o+=s.PO[e]-s.PO[a];memcpy(np+c,s.p.data()+a,4*(e-a));c+=e-a;}
  link(last,sh,1);link(F1?s.p[F1-1]:N,sh,-1);
  if(s.cost+dC>B)return false;
  double f0=s.F()-pressure*w.total-(price-1)*s.cost*INV_B;
  memcpy(s.p.data()+F0,np,4*c);s.rebuild(F0,F1-1);s.cost+=dC;s.Gi+=dG;s.Ei+=dE;s.syncGE();
  if(win){int was=w.total,old=was?w.prefix[F1]-w.prefix[F0]:0,now=0;for(int i=F0;i<F1;i++)w.refresh(s,i),now+=w.D[i];int diff=now-old;w.total+=diff;
   if(w.total){for(int i=was?F0:0;i<(was?F1:N);++i)w.prefix[i+1]=w.prefix[i]+w.D[i];if(was&&diff)for(int i=F1+1;i<=N;i++)w.prefix[i]+=diff;}}
  ++moved;won+=s.F()-pressure*w.total-(price-1)*s.cost*INV_B-f0;
  return true;
 }
 float lastP=-1,cutoff=1e-30f;long states=0;
} regroup;
