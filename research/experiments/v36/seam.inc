struct Trail{
 static constexpr int L=32;
 struct Node{Move a;int seam;};
 int depth=atoi(envs("DEP","9")),choices=atoi(envs("CHOICES","5")),scans=atoi(envs("SCANS","20"));
 int tabu=atoi(envs("TABU","1")),bias=atoi(envs("BIAS","6")),span=atoi(envs("SPAN","5"));
 double credit=atof(envs("CR",".82")),wander=atof(envs("WANDER",".08")),cap=atof(envs("CAP",".75"));
 double room=atof(envs("ROOM",".55")),drop=atof(envs("DROP",".95")),grow=atof(envs("GROW",".93"));
 double goal=atof(envs("GOAL",".044")),floor=atof(envs("FLOOR",".006"));
 int banned[505][505]={};
 long long probes=0,applied=0,moves=0,best=0,accepted=0;
 int epoch=0;
 // At every depth rank complete trial orders and continuing routes separately.
 // A continuing route keeps one junction provisional. Only complete trials compete.
 bool step(State&s,WindowPenalty&w,RNG&rng,double T,double pressure,double price){
  int first=rng.range(N+1);
  if(BADN&&(rng.next()&15)<unsigned(bias))first=s.pos[BADA[rng.range(BADN)]]+1;
  if(w.total&&rng.range(8)==0)first=lower_bound(w.prefix,w.prefix+N+1,1+rng.range(w.total))-w.prefix-1+rng.range(2);
  int seam=first,top=-1,len=0;
  Move close,undo[L];double energy=0.,gate=T*shock[rng.next()&65535];
  double unit=.001+38*min(.01,s.invQG),jolt=wander*unit;
  int pen=w.total;
  ++epoch;
  for(int it=0;it<depth;it++){
   int u=seam?s.p[seam-1]:N,v=seam<N?s.p[seam]:N;
   int ro=u<N?min(choices,PREFN[u]):0,ri=v<N?min(choices,nr[v]):0;
   if(!ro&&!ri)break;
   int idx=0;double path=-1e50,next=0,base=energy+pressure*pen;
   Node follow{};uint64_t bits=rng.next();
   int aoffset=int((bits>>50)%unsigned(ro+ri));
   double inv=s.invQG*.001,pc=price*INV_B;
   double cutoff=-room*unit-drop*T;
   for(int j=0;j<scans;j++){
    int z=((j/2)+aoffset)%(ro+ri);
    int A=seam,B0=seam;
    if(z<ro)B0=s.pos[PREF[24*u+z]&65535];
    else A=s.pos[invQ[v][z-ro]]+1;
    if(A==B0||A==B0+1)continue;
    uint64_t r=rng.next();
    int p=min(A,B0),q=max(A,B0);
    int dist=1;
    if(j>=2*(ro+ri))dist=2+int((r&65535)*max(1,span-1)>>16);
    else if((r&7)<3)dist=1+int(((r>>12)&65535)*span>>16);
    bool side=(j^bits)&1;
    int k=A>B0?(side?min(q-1,p+dist):max(p+1,q-dist)):(side?min(N,q+dist):max(0,p-dist));
    if(k==p||k==q)continue;
    int a=min(k,p),c=max(k,q),b=p+q+k-a-c;
    int x=a?s.p[a-1]:N,y=s.p[b-1],z1=s.p[c-1],l=s.p[a],m=s.p[b],n=c==N?N:s.p[c];
    uint32_t h1=junction[x][m],h2=junction[y][n],h3=junction[z1][l];
    uint32_t h=h1+h2+h3,o=junction[x][l]+junction[y][m]+junction[z1][n];
    int G=int(h&524287)-int(o&524287),E=int(h>>19)-int(o>>19);
    ll C=(s.PO[c]-s.PO[b])*(s.PP[b]-s.PP[a])-(s.PP[c]-s.PP[b])*(s.PO[b]-s.PO[a]);
    double rough=base+G*inv-E*.000002-C*pc;
    probes++;
    if(rough<cutoff-credit*cap*unit||C+s.cost>B)continue;
    bool ban=tabu&&max({banned[x][m],banned[y][n],banned[z1][l]})==epoch;
    if(ban&&(tabu==1||rough<0))continue;
    auto gap=[&](int x,int y,uint32_t h){return x==N||y==N?0.:(res[x]+bid[y])-(h&524287)*inv+.000002*(h>>19);};
    double z0=gap(x,m,h1),z2=gap(y,n,h2),z3=gap(z1,l,h3);
    double recover=max({z0,z2,z3});
    double favorable=rough+T*shock[(r>>28)&65535];
    double potential=rough+credit*min(cap*unit,recover)+jolt*shock[(r>>44)&65535];
    if(favorable<=gate&&(potential<=path||it+1>=depth))continue;
    Move h0;h0.a=a;h0.b=b;h0.c=c-1;h0.dGi=G;h0.dEi=E;h0.dC=C;
    auto no=[](int){return false;};int d=w.delta(s,h0,w.before(h0),no);
    if(d==w.forbidden)continue;
    double exact=deltaF(s,h0,1,price)+energy-pressure*d;
    favorable+=exact-rough;potential+=exact-rough;
    if(favorable<=gate&&potential<=path)continue;
    if(!precedenceBlock(s,h0))continue;
    if(favorable>gate)gate=favorable,top=it,close=h0;
    if(potential>path&&!ban){
     path=potential;follow.a=h0;next=exact;idx=d;
     follow.seam=z0==recover?a:z2==recover?c:a+c-b;
     cutoff=max(cutoff,min(path-jolt*7,gate-T*9));
    }
   }
   if(!follow.a.b||it+1==depth||path<-room*unit-drop*T||next<-grow*unit-3*T)break;
   Move h=follow.a;
   for(int a:{h.a,h.b,h.c+1})banned[a?s.p[a-1]:N][a<N?s.p[a]:N]=epoch;
   Move &back=undo[len++];back.a=h.a;back.c=h.c;back.b=h.a+h.c+1-h.b;
   back.dC=-h.dC;back.dGi=-h.dGi;back.dEi=-h.dEi;
   applyMove(s,h);w.update(s,h,idx);
   pen=w.total;energy=next;seam=follow.seam;
   applied++;
  }
  auto go=[&](const Move&a){
   auto no=[](int){return false;};
   int diff=w.delta(s,a,w.before(a),no);
   if(diff==w.forbidden)abort();
   applyMove(s,a);w.update(s,a,diff);
  };
  while(len>max(0,top))go(undo[--len]);
  if(top<0)return false;
  go(close);accepted++;moves+=top+1;
  if(!w.total){double before=BEST_F;offerBest(s);best+=before<BEST_F;}
  return true;
 }
 void run(State&s,WindowPenalty&w,RNG&rng,double deadline,double price,double pressure,double invT,unsigned shortlist){
  double from=elapsed(),rate=1/max(1e-8,deadline-from);
  double unit=.001+38*min(.01,s.invQG),T=1./invT,start=clamp(pressure,unit*.024,unit*.081),adj=0;
  int vol=0,valid=0;
  for(int t=0;;t++){
   if(!(t&127)){
    double now=elapsed();if(now>=deadline)break;
    double frac=(now-from)*rate,aim=goal*pow(floor/goal,frac);
    if(t&&!(t&1023)){
     adj=clamp(adj+clamp(-.09*log(.1+vol/(aim*1024)),-.12,.12),-2.,1.4);
     start=clamp(start*exp(.10*(.07-valid/1024.)),unit*.01,unit*.20);
     vol=valid=0;
    }
    if(!(t&4095)){
     refreshBad(s);if(!(t&16383)){recent.save(s);w.adjust(s);}
    }
    T=unit*.065*pow(.22,frac)*exp(adj);
    pressure=start*pow(2.1,frac*frac);
    for(int h=0;h<4;h++){
     int a=((t>>5)+h)%N;rerank(s,a);fillQ(a,shortlist);
    }
   }
   vol+=step(s,w,rng,T,pressure,1+(price-1)*max(0.,1.-(elapsed()-from)*rate*2.1));valid+=!w.total;
  }
  fprintf(stderr,"TRAIL %d %lld %lld %lld %lld %lld %.3f\n",epoch,probes,applied,accepted,moves,best,adj);
 }
};
