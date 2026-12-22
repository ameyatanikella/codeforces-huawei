// Maintain two broken arcs in a directed tour through a dummy vertex.
// Cutting a third edge and cycling its head with the two openings
// transfers a prefix or suffix between the paths. Every extension has
// a unique oriented closure. Select one link to install and carry the
// other two for the next step. A closure and its open extension have
// distinct scores. An unfinished path need not respect every precedence.
struct TwoOpen{
 int mode=0;
 long calls=0,evaluated=0,walks=0,checked=0,inverted=0,returned=0,chained=0,crossed=0,deep=0;
 double elapsedTotal=0.;
 State work;
 WindowPenalty box;
 // Each reversed arc has exactly one endpoint in the shorter piece.
 int violations(const State&s,const Move&m,int old,int limit){
  int a=m.a,b=m.b,d=m.c+1,cnt=old;
  if(!limit)return int(!precedenceBlock(s,m));
  bool left=b-a<=d-b;
  int u=left?a:b,v=left?b:d,lo0=left?b:a,len=left?d-b:b-a;
  for(int k=u;k<v;k++){
   int i=s.p[k];
   for(int x:left?succ[i]:pred[i])if(unsigned(s.pos[x]-lo0)<unsigned(len)&&++cnt>old+limit)return cnt;
   if(old)for(int x:left?pred[i]:succ[i])cnt-=unsigned(s.pos[x]-lo0)<unsigned(len);
  }
  return cnt;
 }
 void verify(const State&s,const WindowPenalty&w,int inversions){
  ++checked;ll g,e;fullGEi(s.p,g,e);
  if(g!=s.Gi||e!=s.Ei||s.cost!=fullCost(s.p))abort();
  int error=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];if(s.pos[u]!=i||w.distance(u,i)>8)abort();
   for(int v:succ[u])inversions-=s.pos[v]<i;
   error+=w.distance(u,i)*w.multiplier[u];
   if(w.total&&w.prefix[i+1]!=error)abort();
   if(s.PO[i+1]-s.PO[i]!=O[u]||s.PP[i+1]-s.PP[i]!=PIN[u])abort();
  }
  if(inversions||error!=w.total)abort();
 }
 bool run(State&live,WindowPenalty&win,RNG&r,double invT,double price,double pressure){
  ++calls;
  int u=BADN&&r.range(3)?BADA[r.range(BADN)]:r.range(N);
  int p=live.pos[u]+1,q;
  if((mode&2)||(!PREFN[u]||!r.range(4))){
   q=p+(r.range(2)?1:-1)*(1+r.range(5));
   if(q<0||q>N)q=r.range(N+1);
  }else if(p<N&&nr[live.p[p]]&&r.range(2)){
   int v=live.p[p];q=live.pos[invQ[v][r.range(min(6,nr[v]))]]+1;
  }else q=live.pos[tableQ[u][r.range(32)]&65535];
  if(q==p)return false;
  work=live;box=win;
  auto&s=work;auto&w=box;
  int limit=mode&4?0:mode&8?4:1;
  double heat=(mode&16?.44:mode&32?1.52:.91)/invT;
  double room=coins[r.next()&4095]*heat,top=0;
  int cap=mode&64?14:mode&128?4:8;
  int count=0,hit=0;
  array<ll,3> seen[20];bool broken=false;
  int bestDepth=0;
  double credit=mode&256?.52:mode&512?.98:.79;
  double scale=.001+38*min(.01,s.invQG);
  int final[505],debt=0;
  for(int level=0;level<cap;level++){
   if(p>q)swap(p,q);
   seen[level]={s.cost,s.Gi,s.Ei};
   double best=-(mode&1024?.68:.35)*scale,remain=0.;
   Move take,finish;
   int left=0,right=0,pay=0,full=0,next=0;
   int X=p?s.p[p-1]:N,Y=q?s.p[q-1]:N;
   int A=p<N?s.p[p]:N,D=q<N?s.p[q]:N;
   uint32_t old=junction[X][A]+junction[Y][D];
   ll o1=s.PO[p],h1=s.PP[p],o2=s.PO[q]-o1,h2=s.PP[q]-h1;
   // The sign of the determinant depends on the order of the cuts.
   // The two cases outside [p,q] have the same orientation.
   auto loss=[&](int a,int b){
    if(a==N||b==N)return 0.;
    uint32_t e=junction[a][b];
    return clamp(res[a]+bid[b]-(e&524287)*(.001*s.invQG)+(e>>19)*2.e-6,0.,.88*scale);
   };
   for(int t=0;t<=N;t++){
    if(t==p||t==q)continue;
    int a=min(t,p),d=max(t,q),b=p+q+t-a-d;
    if(!w.freeAll&&(w.HIK[a]+d-b>8||w.LOK[b]+b-a>8))continue;
    int Z=t?s.p[t-1]:N,F=t<N?s.p[t]:N;
    bool inside=p<t&&t<q;
    uint32_t nn=inside?junction[X][F]+junction[Z][D]+junction[Y][A]:junction[X][D]+junction[Y][F]+junction[Z][A];
    uint32_t oo=old+junction[Z][F];
    Move m;m.a=a;m.b=b;m.c=d-1;
    m.dGi=int(nn&524287)-int(oo&524287);m.dEi=int(nn>>19)-int(oo>>19);
    m.dC=(s.PO[t]-o1)*h2-(s.PP[t]-h1)*o2;
    if(inside)m.dC=-m.dC;
    ++evaluated;
    double val=room+m.dGi*.001*s.invQG-.000002*m.dEi-price*m.dC*INV_B;
    int prior=w.before(m);
    double base=val+pressure*prior;
    if(base+3.5*scale<=min(top,best))continue;
    double bonus=mode&2048?0.:relief.add(s,m);
    val+=bonus;
    if(val+pressure*prior+1.76*credit*scale<=min(top,best))continue;
    int i=a?s.p[a-1]:N,j=s.p[b-1],k=s.p[d-1];
    int v=s.p[b],x=d<N?s.p[d]:N,y=s.p[a];
    double one=loss(i,v),two=loss(k,y),three=loss(j,x);
    double low=min({one,two,three});
    double rebate=credit*(one+two+three-low);
    if(val+pressure*prior+rebate<=min(top,best))continue;
    int diff=w.delta(s,m,prior,[](int){return false;});
    if(diff==w.forbidden)continue;
    double gain=val-diff*pressure;
    if(gain<=top&&gain+rebate<=best)continue;
    int inv=violations(s,m,count,limit);
    if(inv>limit)continue;
    array<ll,3> cur={s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi};
    int h=0;while(h<=level&&seen[h]!=cur)++h;
    if(h<=level)continue;
    gain+=dlogqFast(s.G,s.invQG,.001*m.dGi)-.001*m.dGi*s.invQG;
    if(!inv&&cur[0]<=B&&gain>top&&!tide.avoid(s,m,gain)){
     top=gain;finish=m;full=diff+w.total;
    }
    double key=gain+rebate-inv*(mode&4096?.064:.19)*scale;
    if(mode&8192)key+=.46*heat*(r.uni()-.5);
    if(key<=best)continue;
    int middle=a+d-b;
    left=one==low?middle:a;right=one!=low&&three==low?middle:d;
    best=key;next=inv;remain=gain;take=m;pay=diff;
   }
   if(finish.b){
    copy_n(s.p.data(),N,final);
    rotate(final+finish.a,final+finish.b,final+finish.c+1);
    debt=full;bestDepth=level+1;hit=broken;
    if(!(mode&1))break;
   }
   if(!take.b)break;
   turn(s,w,take,pay);room=remain;count=next;
   ++walks;inverted+=count!=0;broken|=count!=0;
   if(mode&65536)verify(s,w,count);
   p=left;q=right;
   if(p==q)break;
  }
  if(!bestDepth)return false;
  copy_n(final,N,live.p.begin());
  live.rebuild(0,N-1);live.cost=fullCost(live.p);fullGEi(live.p,live.Gi,live.Ei);live.syncGE();
  Move m;m.c=N-1;win.update(live,m,debt-win.total);
  if(mode&65536){verify(live,win,0);if(live.cost>B)abort();}
  tide.record(live);if(!win.total)offerBest(live);
  ++returned;chained+=bestDepth>1;crossed+=hit;deep+=bestDepth;
  return true;
 }
} twoOpen;
