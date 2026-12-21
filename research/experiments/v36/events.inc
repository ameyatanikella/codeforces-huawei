struct EventLoop{
 int pairs=atoi(envs("PAIRS","6")),sizes=atoi(envs("SIZES","3"));
 int pace=atoi(envs("PACE","5")),tmax=atoi(envs("TMAX","7")),focus=atoi(envs("FOCUS","6"));
 int source=atoi(envs("SRC","0")),both=atoi(envs("BOTH","0"));
 double coverage=atof(envs("COVER",".86")),heat=atof(envs("HEAT","1.2")),fee=atof(envs("FEE",".21")),favor=atof(envs("FAVOR","1"));
 double lambda=atof(envs("LAMBDA","1")),target=atof(envs("TARGET","1"));
 long long calls=0,samples=0,filtered=0,root=0,repaired=0,changed=0;
 // For a sampled set of directed junction requests, score a run of admissible
 // third cuts; compete both a complete rotation and an option needing more work.
 bool propose(State&s,WindowPenalty&w,RNG&rng,double price,double penalty,double T,double frac){
  double direct=T*shock[rng.next()&65535],rank=-1.e10;
  Move one,many;int dm=0;double cost=0,coin=coins[rng.next()&4095]*T;
  double pc=price*INV_B,sg=s.invQG*.001,unit=.001+38*min(.01,s.invQG);
  double basepen=penalty*w.total;
  double cutoff=-coin*3-unit*1.35,cap=unit*1.10,credit=coverage;
  double floor=-coin*(2.4+4.5*frac*frac)*favor;
  int start=rng.range(N);
  calls++;
  for(int i=0;i<pairs;i++){
   uint64_t k=rng.next();int a=(uint64_t(uint32_t(k))*N)>>32;
   if(BADN&&int(k>>48&15)<focus)a=BADA[((k>>16&65535)*BADN)>>16];
   if(source&&i&&i%source)a=start;
   start=a;
   int z=tableQ[a][k>>36&31],b=z&65535;
   if((k>>47&7)==0&&recent.count){b=recent.next[a][((k>>56)*recent.count)>>8];if(b<0)continue;z=b;}
   int x=s.pos[a]+1,y=s.pos[b];
   if(x==y||x==y+1)continue;
   bool side=(z>>16&&(k>>42&3))?bool(z>>17):bool(k>>45&1);
   int l=min(x,y),h=max(x,y);
   int lb=l?s.p[l-1]:N,hb=s.p[h-1],lf=s.p[l],hf=h<N?s.p[h]:N;
   int off=(k>>53&7)<5?1:1+int((k>>56)*6>>8);
   for(int key=0;key<(both?2:1);key++,side=!side){
    if(WindowPenalty::distance(side?b:a,side?x-(x>y):y-(x<=y))>8)continue;
    int m=side?y:x;
    int span=x>y?h-l-1:side?N-h:l;
    if(span<1)continue;
    int d=off>span?1:off;
    for(int j=0;j<min(sizes,span);j++,d=d==span?1:d+1){
     int p=m+(side?d:-d);int L=min(l,p),R=max(h,p),M=h+l+p-L-R;
     int bp=p?s.p[p-1]:N,fp=p<N?s.p[p]:N;
     int t0=p<l?bp:lb,t1=p<l?lb:p<h?bp:hb,t2=p<h?hb:bp;
     int f0=p<l?fp:lf,f1=p<l?lf:p<h?fp:hf,f2=p<h?hf:fp;
     uint32_t q0=junction[t0][f1],q1=junction[t1][f2],q2=junction[t2][f0];
     uint32_t n=q0+q1+q2,o=junction[t0][f0]+junction[t1][f1]+junction[t2][f2];
     int g=int(n&524287)-int(o&524287),e=int(n>>19)-int(o>>19);
     ll c=(s.PO[R]-s.PO[M])*(s.PP[M]-s.PP[L])-(s.PP[R]-s.PP[M])*(s.PO[M]-s.PO[L]);
     double val=g*sg-e*.000002-pc*c;
     samples++;
     if(val+basepen<cutoff||s.cost+c>B)continue;
     auto loss=[&](int u,int v,uint32_t z){
      return u==N||v==N?0.:res[u]+bid[v]-(z&524287)*sg+(z>>19)*.000002;
     };
     double gain=min(cap,max({loss(t0,f1,q0),loss(t1,f2,q1),loss(t2,f0,q2)}))*credit;
     if(gain+val+basepen<=floor&&val+basepen<-7*T)continue;
     uint64_t coin0=rng.next();
     double fast=val+T*shock[coin0&65535];
     double mod=val+gain-fee*unit+T*heat*shock[(coin0>>32)&65535];
     if(fast+basepen<direct&&mod+basepen<rank)continue;
     Move a;a.a=L;a.b=M;a.c=R-1;a.dGi=g;a.dEi=e;a.dC=c;
     int old=w.before(a);
     if(fast+penalty*old<=direct&&mod+penalty*old<=rank)continue;
     auto no=[](int){return false;};
     int dx=w.delta(s,a,old,no);if(dx==w.forbidden)continue;
     double delta=deltaF(s,a,1,price);double fit=delta-penalty*dx;
     fast+=fit-val;mod+=fit-val;
     if(fast<=direct&&mod<=rank)continue;
     if(!precedenceBlock(s,a))continue;
     filtered++;
     if(fast>direct)one=a,direct=fast,dm=dx;
     if(mod>rank&&fit+max(0.,gain)>floor&&fit+coin<=0)many=a,rank=mod,cost=delta;
    }
   }
  }
  if(many.b&&rank>direct-lambda*unit){
   ++root;prevDepth=frac<.56?0:tmax;extension=recovery*T;
   if(chainStep(s,w,many,cost+coin,price,penalty,prevDepth)){
    repaired++;return true;
   }
  }
  if(!one.b)return false;
  applyMove(s,one);w.update(s,one,dm);changed++;
  return true;
 }
};
