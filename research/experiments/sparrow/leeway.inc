// A side search may reverse a few dependencies, then exchange one
// outstanding violation for another. Keep its state separate. Only a
// closed path can replace the real route.
struct Leeway{
 int mode=0;
 RNG r{180151617};
 struct List{
  int n=0,u[4],v[4];
  bool append(int x,int y,int cap){
   if(n>=cap)return false;
   u[n]=x;v[n]=y;++n;return true;
  }
  bool next(const State&s,const Move&m,List&t,int cap)const{
   int a=m.a,b=m.b,c=m.c+1;
   t.n=0;
   // A reversed arc is repaired iff the two ends exchange sides.
   for(int k=0;k<n;k++){
    int y=s.pos[v[k]],x=s.pos[u[k]];
    if(!(a<=y&&y<b&&b<=x&&x<c))t.append(u[k],v[k],cap);
   }
   // Only arcs across the two pieces can become newly reversed.
   if(b-a<=c-b){
    for(int k=a;k<b;k++){
     int x=s.p[k];for(int y:succ[x])if(s.pos[y]>=b&&s.pos[y]<c&&!t.append(x,y,cap))return false;
    }
   }else{
    for(int k=b;k<c;k++){
     int y=s.p[k];for(int x:pred[y])if(s.pos[x]>=a&&s.pos[x]<b&&!t.append(x,y,cap))return false;
    }
   }
   return true;
  }
 };
 State path;
 WindowPenalty window;
 AUDIT
 bool move(const State&s,const List&cur,Move&h,int t){
  int id=r.range(cur.n);
  int a=s.pos[cur.v[id]],b=s.pos[cur.u[id]];
  if(a>=b)return false;
  bool side=t&1;
  int l=t<2?1:1+r.range(1+r.range(7));
  int lead=t>=6?r.range(l):0;
  int q=t<2?0:r.range(1+r.range(t<6?6:28));
  if(!side){
   h.a=max(0,a-lead);h.b=min(b,h.a+l);h.c=min(N-1,b+q);
   int v=s.p[h.a];
   if(t>=4&&nr[v]){
    int k=s.pos[invQ[v][r.range(min(nr[v],6))]];
    if(k>=b)h.c=k;
   }
  }else{
   h.c=min(N-1,b+lead);h.b=max(a+1,h.c+1-l);h.a=max(0,a-q);
   int u=s.p[h.c];
   if(t>=4&&PREFN[u]){
    int k=s.pos[PREF[24*u+r.range(min(6,PREFN[u]))]&65535];
    if(k<=a)h.a=k;
   }
  }
  deltaBlock(s,h);return true;
 }
 bool walk(State&s,WindowPenalty&w,const Move&m,int bill,double start,double f,double price,double pressure){
  if(!(mode&1)||f<.053||f>.967||r.range(mode&2?4:mode&4?64:16))return false;
  int cap=mode&8?1:mode&16?3:2;
  List first,cur{};
  if(!first.next(s,m,cur,cap)||!cur.n)return false;
  path=s;window=w;
  turn(path,window,m,bill);
  double left=start;
  OPEN
  for(int step=0;step<(mode&32?6:3);step++){
   Move best,exit0;
   double rank=-1e100,retain=0,top=-2.*scal,full=0;
   int bestPay=0,leave=0;
   List keep{};
   CHECK
   for(int t=0;t<(mode&64?24:12);t++){
    Move h;
    if(t>=8&&!(t&2)&&!(mode&128)){
     if(!quick(path,r,h))continue;
    }else if(!move(path,cur,h,t))continue;
    TRIAL
    double value=left+deltaF(path,h,1,price)+relief.add(path,h);
    int q=window.before(h);
    if(value+pressure*q<min(0.,rank)-1.25*scal)continue;
    int p=window.delta(path,h,q,[](int){return false;});
    if(p==window.forbidden)continue;
    List fresh{};
    if(!cur.next(path,h,fresh,cap))continue;
    double gain=value-p*pressure;
    if(!fresh.n){
     if(path.Gi+h.dGi==s.Gi&&path.Ei+h.dEi==s.Ei&&path.cost+h.dC==s.cost)continue;
     if(gain>top&&!tide.avoid(path,h,gain)){
      top=gain;exit0=h;leave=p;full=value;
     }
    }else{
     double key=gain-fresh.n*(mode&256?.52:.21)*scal;
     if(key>rank){best=h;retain=gain;rank=key;bestPay=p;keep=fresh;}
    }
   }
   if(exit0.b&&top>0){
    turn(path,window,exit0,leave);CLOSED
   }else if(exit0.b&&!(mode&512)&&top>-.58*scal){
    prevDepth=mode&1024?layers:3;
    if(chainStep(path,window,exit0,full,price,pressure,prevDepth)){CHAIN}
   }
   if(!best.b||retain<-(mode&2048?1.45:.76)*scal)return false;
   cur=keep;left=retain;
   turn(path,window,best,bestPay);
   NEXT
  }
  return false;
 }
} leeway;
