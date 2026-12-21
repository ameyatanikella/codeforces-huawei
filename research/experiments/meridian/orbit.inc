// Both ends of a severed arc select replacements. For a cut k enumerate
// k -> i -> j -> k. The three unbroken fragments retain internal order.
// The first two new links may come from different reference solutions.
struct Orbit{
 int mode=0;
 bool place(State&s,WindowPenalty&w,RNG&r,double price,double pressure,double invT){
  int k=1+r.range(N-1);
  if(BADN&&r.range(8)<(mode&1?7:4))k=min(N-1,s.pos[BADA[r.range(BADN)]]+1);
  int u=s.p[k-1],v=s.p[k];
  int l[12],b[12],nl=0,nb=0,breadth=mode&2?7:4;
  auto push=[&](int *p,int&n,int q){
   if(q==k||q<0||q>N||n>=12)return;
   for(int h=0;h<n;h++)if(p[h]==q)return;
   p[n++]=q;
  };
  if(!(mode&4)&&recent.count>=4){
   int ref=r.range(recent.count);
   for(int j=0;j<min(12,recent.count);j++){
    int t=(ref+j)%recent.count;
    int a=recent.next[u][t],c=chronicle.parent[v][t];
    if(a>=0&&nl<2)push(l,nl,s.pos[a]);
    if(c>=0&&nb<2)push(b,nb,s.pos[c]+1);
    if(nl>=2&&nb>=2)break;
   }
  }
  for(int z=0;z<min(breadth,PREFN[u]);z++)push(l,nl,s.pos[PREF[24*u+z]&65535]);
  for(int z=0;z<min(breadth,nr[v]);z++)push(b,nb,s.pos[invQ[v][z]]+1);
  if(mode&8){
   push(l,nl,k-1);push(b,nb,k+1);
   push(l,nl,k-coalBwd[u]);push(b,nb,k+coalFwd[v]);
  }
  double coin=coins[r.next()&4095]/invT;
  double best=-(mode&16?.04:.18)*scal,cash=0;
  Move ans;int diff=0;
  unsigned salt=int(r.next());
  for(int h=0;h<nl;h++)for(int t=0;t<nb;t++){
   int i=l[h],j=b[t];
   // Exactly one descent in the three cyclic cut indices.
   if(i==j||(k>i)+(i>j)+(j>k)!=1)continue;
   Move m;int a=m.a=min({i,j,k}),e=max({i,j,k}),c=m.b=i+j+k-a-e;m.c=e-1;
   if(!w.freeAll&&(w.HIK[a]+e-c>8||w.LOK[c]+c-a>8))continue;
   deltaBlock(s,m);
   double y=deltaF(s,m,1,price)+coin+relief.add(s,m);
   if(y+pressure*w.before(m)<-.60*scal)continue;
   double extra=0;
   if(!(mode&32)){
    auto loss=[&](int x,int z){
     if(!x||z==N)return 0.;
     int a=s.p[x-1],b=s.p[z];unsigned q=junction[a][b];
     return res[a]+bid[b]-(q&524287)*.001*s.invQG+(q>>19)*.000002;
    };
    extra=.77*clamp(max({loss(k,i),loss(i,j),loss(j,k)}),0.,.55*scal);
   }
   double noise=(mode&64?0.:.25)*shock[(salt+h*12+t)&65535]/invT;
   if(y+pressure*w.before(m)+max(extra,.29*scal)+noise<=best)continue;
   int d=w.delta(s,m,w.before(m),[](int){return false;});
   if(d==w.forbidden)continue;
   double net=y-pressure*d;
   double key=net+noise+(net>0?.29*scal:extra);
   if(key<=best||!precedenceBlock(s,m))continue;
   if(net>0&&tide.avoid(s,m,net))continue;
   best=key;ans=m;cash=y;diff=d;
  }
  if(!ans.b)return false;
  if(cash>pressure*diff)turn(s,w,ans,diff);
  else{
   if(mode&128)return false;
   prevDepth=layers;
   if(!chainStep(s,w,ans,cash,price,pressure,prevDepth))return false;
  }
  tide.record(s);if(!w.total)offerBest(s);return true;
 }
} orbit;
