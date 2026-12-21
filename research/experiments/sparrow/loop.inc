struct LoopSearch {
 // One live cut. Reconnect two exposed ends, taxing the third only
 // as a potential until the walk closes. Undo the path on failure.
 int variant,K,outer;
 double unit,fee,temperature,gamma,ratio,inv;
 int F[505][24],R[505][24],nf[505],nr0[505];
 int last[505][505],seq=0;
 float val[505][505],loss[505][505];
 long long rolls=0,depthsum=0,accepts=0,highs=0,feasible=0;
 void setup(State&s){
  unit=.001+38*s.invQG;inv=INV_B/unit;
  static float rank[505][505];
  for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
   unsigned z=junction[i][j];
   val[i][j]=((z&524287)*.001*s.invQG-(z>>19)*.000002)/unit;
   loss[i][j]=((i==N?0:res[i])+(j==N?0:bid[j]))/unit-val[i][j];
   if(i==N||j==N)continue;
   int a=s.pos[i],b=s.pos[j];
   auto bill=[&](int u,int k,int t){
    double z=((s.PO[k]-s.PO[t])*PIN[u]-(s.PP[k]-s.PP[t])*O[u])*inv;
    return clamp(z,-.6,1.5)+min(1.,.25*WindowPenalty::distance(u,k-(t<k)));
   };
   rank[i][j]=weight[i][j]<-100?-1e6:-loss[i][j]-.75*min(bill(i,b,a),bill(j,a+1,b))-.15*abs(a-b)/N;
  }
  for(int i=0;i<N;i++)for(int side=0;side<2;side++){
   int &n=side?nr0[i]:nf[i],*r=side?R[i]:F[i];
   n=0;float key[24];
   for(int v=0;v<N;v++){
    double z=side?rank[v][i]:rank[i][v];
    if(z<-100||(n==K&&z<=key[K-1]))continue;
    int h=min(n,K-1);
    while(h&&key[h-1]<z)key[h]=key[h-1],r[h]=r[h-1],--h;
    r[h]=v;key[h]=z;n=min(n+1,K);
   }
  }
  double a[505];for(int i=1;i<N;i++)a[i-1]=loss[s.p[i-1]][s.p[i]];
  int idx=(N-1)*8/10;nth_element(a,a+idx,a+N-1);
  gamma=a[idx]+.04;
  if(variant&1)gamma-=.12;
  ratio=(variant&2)?.97:.85;
 }
 bool runChain(State&s,WindowPenalty&w,RNG&r,int g,double room){
  int *p=s.p.data(),*pos=s.pos.data();
  double carry=room,owed=0;
  int cnt=0,delta[64];Move stack[64];
  ++seq;
  for(int d=0;d<48;d++){
   depthsum++;
   int u=g?p[g-1]:N,v=g<N?p[g]:N;
   last[u][v]=seq;
   int n=nf[u],m=nr0[v];
   if(n+m==0)break;
   int next=-1,pay=0;Move keep;
   double target=0,rem=0,newCredit=0;
   int trials=(variant&8)?70:34;
   double tol=coins[r.next()&4095]*temperature;
   double lease=(variant&4)?temperature*1.3:.02;
   if(!d)lease+=.05;
   for(int z=0;z<trials;z++){
    uint64_t bits=r.next();
    bool right=(bits&1);
    if(!m)right=true;if(!n)right=false;
    int rank=int((bits>>32&255)*(bits>>40&255)*(right?n:m)>>16);
    int i=right?g:pos[R[v][rank]]+1,j=right?pos[F[u][rank]]:g;
    if(i==j||i==j+1)continue;
    int k;
    if((bits&14)==0&&n&&m){
     if(right)k=pos[R[v][(bits>>48)*m>>16]]+1;
     else k=pos[F[u][(bits>>48)*n>>16]];
     if(((k>min(i,j))&&(k<max(i,j)))!=(i>j))continue;
    }else{
     int size=1+int((bits>>48&255)*(bits>>56)*outer>>16);
     k=(bits&16)?i-size:j+size;
     if(i>j&&j+size>=i)continue;
    }
    int a=min(min(i,j),k),c=max(max(i,j),k),b=i+j+k-a-c;
    if(a==b||b==c||a<0||c>N)continue;
    if(!w.freeAll&&(w.HIK[a]+c-b>6||w.LOK[b]+b-a>6||w.HIK[b-1]+c-b>6||w.LOK[c-1]+b-a>6))continue;
    int x=a?p[a-1]:N,y=p[b-1],q=p[c-1],A=p[a],D=p[b],C=c==N?N:p[c];
    if(last[x][D]==seq||last[y][C]==seq||last[q][A]==seq)continue;
    float l0=loss[x][D],l1=loss[y][C],l2=loss[q][A];
    float big=max({l0,l1,l2});
    double bonus=max(0.,ratio*(big-gamma));
    ll dc=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
    double gain=loss[x][A]+loss[y][D]+loss[q][C]-l0-l1-l2-dc*inv;
    Move h;h.a=a;h.b=b;h.c=c-1;h.dC=dc;
    double wiggle=temperature*clamp(shock[bits>>16&65535],-2.,4.);
    double slack=tol+wiggle+lease+bonus-owed;
    int old=w.before(h);
    if(gain+fee*old<=min(-carry,target-slack)-1e-5)continue;
    int diff=w.delta(s,h,old,[](int){return false;});
    if(diff==w.forbidden||gain-diff*fee<=min(-carry,target-slack)-1.e-5||!precedenceBlock(s,h))continue;
    unsigned f=junction[x][D]+junction[y][C]+junction[q][A],o=junction[x][A]+junction[y][D]+junction[q][C];
    h.dGi=int(f&524287)-int(o&524287);h.dEi=int(f>>19)-int(o>>19);
    double exact=deltaF(s,h,1)/unit-diff*fee;
    if(exact+carry>1e-10){turn(s,w,h,diff);return true;}
    if(exact+slack>target){
     keep=h;pay=diff;next=big==l0?a:big==l1?c:a+c-b;
     rem=carry+exact;target=exact+slack;newCredit=bonus;
    }
   }
   if(next<0||rem+newCredit<-.34-3.*temperature)break;
   turn(s,w,keep,pay);stack[cnt]=keep;delta[cnt++]=pay;
   g=next;carry=rem;owed=newCredit;
  }
  while(cnt){
   Move &h=stack[--cnt];
   h.b=h.a+h.c+1-h.b;h.dGi=-h.dGi;h.dEi=-h.dEi;h.dC=-h.dC;
   turn(s,w,h,-delta[cnt]);
  }
  return false;
 }
 void run(State&s,RNG&r,double end){
  variant=atoi(envs("MODE","1"));
  K=variant&16?12:20;outer=variant&16?6:10;
  double start=elapsed();
  setup(s);
  WindowPenalty w;fill_n(w.multiplier,N,1);w.init(s);
  w.freeAll=true;for(int i=0;i<N;i++)if(lo[i]||hi[i]!=N-1)w.freeAll=false;
  net.n=0;net.next=0;net.start=0;net.size=1700;
  double t=0,rep=.5,adjust=0;
  int acc=0;
  fee=.19;
  while((t=(elapsed()-start)/(end-start))<.945){
   if(t>=rep){s=BEST;w.init(s);w.total=0;rep+=.5;adjust=0;}
   net.save(s,t);
   double stage=fmod(t,.5)*2.;
   temperature=.040*exp(adjust)*pow(.32,stage);
   fee=clamp(fee*exp(.05*(w.total?.2:-.8)),.065,1.2);
   for(int q=0;q<32;q++){
    int g=r.range(N+1);
    for(int j=0;j<2;j++){
     int k=r.range(N-1)+1;
     if(g&&g<N&&loss[s.p[k-1]][s.p[k]]>loss[s.p[g-1]][s.p[g]])g=k;
    }
    if(w.total&&(r.next()&3)==0){
     int x=1+r.range(w.total);g=lower_bound(w.prefix+1,w.prefix+N+1,x)-w.prefix-(r.next()&1);
    }
    ++rolls;
    if(runChain(s,w,r,g,coins[r.next()&4095]*temperature)){
     acc++;accepts++;
     if(!w.total){
      feasible++;highs+=s.F()>BEST_F;offerBest(s);
     }
    }
    if(!(rolls&511)){adjust=clamp(adjust+clamp(.3-acc*.017,-.18,.18),-1.7,.98);acc=0;}
   }
  }
  s=BEST;if(net.n&&elapsed()<end)net.solve(s,end);
  fprintf(stderr,"tried %lld depth %lld moves %lld legal %lld records %lld\n",rolls,depthsum,accepts,feasible,highs);
 }
};
