// Lift many separate blocks of one length and hand them back to the freed places all at once, drawn from the Boltzmann weights
// (assignment with Gumbel noise). Nobody else changes position, so the allowed windows never block it.
struct Shuffle{
 static constexpr int X=192;
 alignas(32) float c[X][X],v[X],h_[X],d[X],noise[256][256+X];int cs[X],rs[X],fr[2*X],pre[X],id[X],at[X],k=0,L=1;alignas(32) int hd[X],tl[X];bool ready=false;
 alignas(32) float jr[505];
 long calls=0,moved=0,cyc=0,ncyc=0,items=0,agents=0;double guess=0,real_=0,time=0;
 static float mn(VF x){float m=x[0];for(int i=1;i<8;i++)m=min(m,x[i]);return m;}
 void init(RNG&r){if(ready)return;ready=true;for(auto&q:noise)for(int j=0;j<256;j++){double u=(r.range(1048576)+.5)/1048576.;q[j]=-log(-log(u));}for(auto&q:noise)for(int j=0;j<X;j++)q[256+j]=q[j];}
 // smallest and second smallest of c[i]-v
 void two(int i,float&a,float&b,int&ja,int&jb){
  const VF*C=(VF*)c[i],*V=(VF*)v;VF*H=(VF*)h_;const int n=(k+7)/8;VF m=VF{}+1e30f;for(int q=0;q<n;q++){VF x=C[q]-V[q];H[q]=x;m=x<m?x:m;}
  a=mn(m);ja=0;for(int q=0;q<n;q++){VI e=H[q]==a;if(!none(e)){for(int z=0;z<8;z++)if(e[z]){ja=q*8+z;break;}break;}}
  h_[ja]=1e30f;m=VF{}+1e30f;for(int q=0;q<n;q++)m=H[q]<m?H[q]:m;b=mn(m);jb=ja;for(int q=0;q<n;q++){VI e=H[q]==b;if(!none(e)){for(int z=0;z<8;z++)if(e[z]){jb=q*8+z;break;}break;}}
 }
 static bool none(VI x){return !(x[0]|x[1]|x[2]|x[3]|x[4]|x[5]|x[6]|x[7]);}
 void solve(){ // shortest augmenting paths after two rounds of row reduction (Jonker-Volgenant)
  const int n=(k+7)/8;for(int j=0;j<k;j++)cs[j]=rs[j]=-1;
  {VF*V=(VF*)v;for(int q=0;q<n;q++)V[q]=((VF*)c[0])[q];for(int i=1;i<k;i++)for(int q=0;q<n;q++){VF x=((VF*)c[i])[q];V[q]=x<V[q]?x:V[q];}for(int j=k;j<n*8;j++)v[j]=0;}
  int nf=0;for(int i=0;i<k;i++)fr[nf++]=i;
  for(int rep=0;rep<2;rep++){int q=0,p=nf,guard=0;nf=0;
   while(q<p){int i=fr[q++],ja,jb;float a,b;two(i,a,b,ja,jb);int o=cs[ja];bool st=a<b;if(st)v[ja]-=b-a;else if(o>=0)ja=jb,o=cs[jb];
    rs[i]=ja;cs[ja]=i;if(o>=0){rs[o]=-1;if(st&&++guard<20*k)fr[--q]=o;else fr[nf++]=o;}}}
  for(int f=0;f<nf;f++){const int s=fr[f];VF*Dv=(VF*)d,*V=(VF*)v;alignas(32) float open[X];VF*Op=(VF*)open;for(int q=0;q<n;q++)Dv[q]=((VF*)c[s])[q]-V[q],Op[q]=VF{};for(int j=0;j<k;j++)pre[j]=s;for(int j=k;j<n*8;j++)open[j]=1e30f;
   int end=-1,cnt=0;static int done[X];float low=0;
   for(;;){VF m=VF{}+1e30f;for(int q=0;q<n;q++){VF x=Dv[q]+Op[q];m=x<m?x:m;}low=mn(m);int j=-1;for(int q=0;q<n&&j<0;q++){VI e=(Dv[q]+Op[q])==low;if(!none(e))for(int z=0;z<8;z++)if(e[z]){j=q*8+z;break;}}
    if(cs[j]<0){end=j;break;}done[cnt++]=j;open[j]=1e30f;const int i=cs[j];const float u=c[i][j]-v[j]-low;const VF*C=(VF*)c[i];
    for(int q=0;q<n;q++){VF x=C[q]-V[q]-u+Op[q];VI b=x<Dv[q];if(!none(b)){for(int z=0;z<8;z++)if(b[z])d[q*8+z]=x[z],pre[q*8+z]=i;}}}
   for(int q=0;q<cnt;q++)v[done[q]]+=d[done[q]]-low;
   for(int j=end;;){int i=pre[j];cs[j]=i;swap(j,rs[i]);if(i==s)break;}}
 }
 int run(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure,int kmax,double heat){
  init(r);++calls;const bool win=!w.freeAll;{int z=r.range(16);L=z<11?1:z<14?2:3;}
  // places: blocks of length L with at least one agent left standing between them
  const int*P=s.p.data();static bool sel[505];memset(sel,0,sizeof sel);k=0;const int dens=min(15,max(1,int(16.*kmax*(L+1)/N)));
  for(int i=r.range(L+1);i+L<=N;){bool ok=k<kmax&&k<X&&r.range(16)<=dens;for(int q=i;ok&&q<i+L;q++){for(int z:pred[P[q]])if(sel[z])ok=false;if(ok)for(int z:succ[P[q]])if(sel[z])ok=false;}
   if(ok){at[k]=i;hd[k]=P[i];tl[k]=P[i+L-1];for(int q=0;q<L;q++)blk[k][q]=P[i+q];k++;for(int q=i;q<i+L;q++)sel[P[q]]=true;i+=L+1;}else i++;}
  if(k<3)return 0;items+=k;
  const float sl=.001*s.invQG*invT,rl=2e-6*invT,ci=price*INV_B*invT,pc=pressure*invT,g=heat;const int n=(k+7)/8,k0=r.next()&255;
  // value of each block in each place: links by place (rows of the link table), then ordering cost, windows, noise
  static float VAL[X][X+8];alignas(32) static float ob[X],pb[X];
  for(int b=0;b<k;b++){ll o=s.PO[at[b]+L]-s.PO[at[b]],p=s.PP[at[b]+L]-s.PP[at[b]];ob[b]=o;pb[b]=p;}
  for(int a=0;a<k;a++){const int pr=at[a]?P[at[a]-1]:N,nx=at[a]+L<N?P[at[a]+L]:N;const uint32_t*J=junction[pr];
   for(int b=0;b<k;b++){unsigned x=J[hd[b]],y=junction[tl[b]][nx];VAL[a][b]=float(int(x&524287)+int(y&524287))*sl-float(int(x>>19)+int(y>>19))*rl;}}
  static int wl[X],wh[X],al[X],ah[X];
  for(int b=0;b<k;b++){int l=0,h=N,A=-1,Z=N;for(int q=0;q<L;q++){int x=P[at[b]+q];l=max(l,lo[x]-q);h=min(h,hi[x]-q);for(int z:pred[x])A=max(A,s.pos[z]);for(int z:succ[x])Z=min(Z,s.pos[z]);}wl[b]=l;wh[b]=h;al[b]=A;ah[b]=Z;}
  for(int b=0;b<k;b++){const float*nz=noise[(k0+b)&255]+(r.next()&255);const int s0=at[b];
   for(int a=0;a<k;a++){const int s1=at[a];float x=1e6f;
    if(s1>al[b]&&s1+L<=ah[b]){int dl=max(wl[b]-s1,s1-wh[b]);if(dl<=(win?(L>1?0:8):N)){
     float y=VAL[a][b];if(s1!=s0){ll dt,dp;if(s1>s0)dt=s.PO[s1]-s.PO[s0+L],dp=s.PP[s1]-s.PP[s0+L];else dt=-(s.PO[s0]-s.PO[s1+L]),dp=-(s.PP[s0]-s.PP[s1+L]);y-=ci*(pb[b]*float(dt)-ob[b]*float(dp));}
     if(dl>0&&win&&L==1)y-=pc*w.multiplier[P[s0]]*dl;R0[b][a]=y;x=-y-g*nz[a];}}
    if(a==b&&x>1e5f){float y=VAL[a][b];R0[b][a]=y;x=-y-g*nz[a];}
    c[b][a]=x;}
   for(int a=k;a<n*8;a++)c[b][a]=1e9f;}
  solve();
  // apply cycle by cycle, correcting the linear cost estimate with the exact change
  static int np[512];int done=0;static bool vis[X];memset(vis,0,sizeof vis);
  for(int b0=0;b0<k;b0++)if(!vis[b0]&&rs[b0]!=b0){int cy[X],m=0;for(int b=b0;!vis[b];b=rs[b])vis[b]=true,cy[m++]=b;++ncyc;
   int F0=N,F1=0;bool bad=false;for(int q=0;q<m;q++){int b=cy[q],a=rs[b];F0=min(F0,at[a]);F1=max(F1,at[a]+L);if(c[b][a]>1e5f)bad=true;}
   if(bad)continue;
   // exact change
   {int f=max(0,F0-1),t=min(N,F1+1);memcpy(np+f,P+f,4*(t-f));}for(int q=0;q<m;q++){int b=cy[q],a=rs[b];memcpy(np+at[a],item(b),4*L);}
   ll dG=0,dE=0;for(int q=0;q<m;q++){int a=rs[cy[q]];for(int e:{at[a],at[a]+L}){if(e<=0||e>=N)continue;unsigned x=junction[np[e-1]][np[e]],y=s.link[P[e-1]];dG+=int(x&524287)-int(y&524287);dE+=int(x>>19)-int(y>>19);}}
   ll t=s.PO[F0],co=0;{ll t0=t,c0=0;for(int q=F0;q<F1;q++){co+=t*PIN[np[q]];t+=O[np[q]];c0+=t0*PIN[P[q]];t0+=O[P[q]];}co-=c0;}
   if(s.cost+co>B)continue;int dw=0;if(win){for(int q=0;q<m;q++){int b=cy[q],a=rs[b];for(int z=0;z<L;z++){int x=np[at[a]+z],D=WindowPenalty::distance(x,at[a]+z);if(D>8)bad=true;dw+=w.multiplier[x]*D-w.D[at[a]+z];}}if(bad)continue;}
   double linear=0;for(int q=0;q<m;q++){int b=cy[q],a=rs[b];linear+=raw(b,a)-raw(b,b);}
   Move mv;mv.a=F0;mv.b=F0;mv.c=F1-1;mv.dC=co;mv.dGi=dG;mv.dEi=dE;double ex=(deltaF(s,mv,1,price)-pressure*dw)*invT;
   if(ex<linear&&coins[r.next()&4095]<linear-ex)continue; // Metropolis correction
    memcpy(s.p.data()+F0,np+F0,4*(F1-F0));s.rebuild(F0,F1-1);s.cost+=co;s.Gi+=dG;s.Ei+=dE;s.syncGE();
   if(win){int was=w.total;for(int q=0;q<m;q++)for(int z=0;z<L;z++)w.refresh(s,at[rs[cy[q]]]+z);w.total+=dw;if(w.total){for(int q=was?F0:0;q<(was?F1:N);++q)w.prefix[q+1]=w.prefix[q]+w.D[q];if(was&&dw)for(int q=F1+1;q<=N;q++)w.prefix[q]+=dw;}}
   ++cyc;++done;agents+=m*L;guess+=linear;real_+=ex;
  CHECKSTATE
  }
  moved+=done>0;return done;
 }
 const int*item(int b)const{return blk[b];}
 int blk[X][3];alignas(32) float R0[X][X];
 float raw(int b,int a)const{return R0[b][a];}
} mixer;
