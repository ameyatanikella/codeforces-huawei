// A rotation AB -> BA is sometimes blocked by arcs from A to B.
// In BA every such arc has its target before its source. A second
// rotation can fix all crossings at once. Its first block must
// contain every target and its second block every source.
struct Barrier{
 int mode=0;
 long asked=0,opened=0,tested=0,legal=0,direct=0,deep=0,landed=0,high=0,audits=0;
 void show(long it){
  fprintf(stderr,"barrier %d %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\n",mode,it,asked,opened,tested,legal,direct,deep,landed,high,audits);
 }
 RNG dice{1953716487};
 bool build(State&s,WindowPenalty&w,const Move&m,double room,double price,double pressure,double fraction,bool missed){
  if((mode&8192)||(missed?(mode&16):(mode&32))||fraction<(mode&64?.35:.043))return false;
  if(dice.range(16)>=(mode&1?16:mode&2?1:4))return false;
  ++asked;
  int a=m.a,b=m.b,d=m.c+1,k=a+d-b;
  int l=N,u=-1,h=N,r=-1;
  auto add=[&](int x,int y){
   int after=x+d-b,before=y+a-b;
   l=min(l,before);u=max(u,before);
   h=min(h,after);r=max(r,after);
  };
  if(b-a<d-b){
   for(int i=a;i<b;i++)for(int t:succ[s.p[i]]){
    int j=s.pos[t];
    if(b<=j&&j<d)add(i,j);
   }
  }else{
   for(int j=b;j<d;j++)for(int t:pred[s.p[j]]){
    int i=s.pos[t];
    if(a<=i&&i<b)add(i,j);
   }
  }
  if(r<0)return false;
  auto no=[](int){return false;};
  int owed=w.delta(s,m,w.before(m),no);
  if(owed==w.forbidden)return false;
  ++opened;
  room-=pressure*owed;
  turn(s,w,m,owed);
  double best=mode&4?-extension-.33*scal:0.,credit=0.;
  Move pick;int pay=0;
  int first[5]={a,l,a-1,l-1,0};
  int mid[5]={k,u+1,h,k-1,k+1};
  int end[5]={d,r+1,d+1,r+2,N};
  auto inspect=[&](int x,int y,int z){
   if(x<0||x>l||y<=u||y>h||z<=r||z>N)return;
   if(x==a&&y==k&&z==d)return;
   ++tested;
   Move t;t.a=x;t.b=y;t.c=z-1;
   deltaBlock(s,t);
   double free=room+deltaF(s,t,1,price)+relief.add(s,t);
   int old=w.before(t);
   if(free+pressure*old<=best)return;
   int q=w.delta(s,t,old,no);
   double g=free-q*pressure;
   if(q==w.forbidden||g<=best||tide.avoid(s,t,g)||!precedenceBlock(s,t))return;
   ++legal;
   best=g;credit=free;pick=t;pay=q;
  };
  // Anchor a cut at a damaged endpoint, a freshly established seam,
  // or one position beyond the old seam to preserve a neighboring link.
  const int span=mode&8?4:2;
  for(int i=0;i<span;i++)for(int j=0;j<(mode&8?5:3);j++)for(int z=0;z<span;z++){
   if((i&&first[i]==a)||(j&&mid[j]==k)||(z&&end[z]==d))continue;
   inspect(first[i],mid[j],end[z]);
  }
  if(mode&128)for(int j=0;j<3;j++){
   int y=mid[j];
   int s0=s.p[y],t=s.p[y-1];
   for(int i=0;i<min(nr[s0],6);++i){
    int x=s.pos[invQ[s0][i]]+1;
    inspect(x,y,d);inspect(x,y,r+1);
   }
   for(int i=0;i<min(PREFN[t],6);++i){
    int z=s.pos[PREF[24*t+i]&65535];
    inspect(a,y,z);inspect(l,y,z);
   }
  }
  if(best>0){
   ++direct;
   turn(s,w,pick,pay);return true;
  }
  if(pick.b&&(mode&4)){
   ++deep;
   prevDepth=mode&256?layers:4;
   if(chainStep(s,w,pick,credit,price,pressure,prevDepth)){
    ++landed;
    return true;
   }
  }
  Move inv;inv.a=a;inv.b=k;inv.c=d-1;inv.dC=-m.dC;inv.dGi=-m.dGi;inv.dEi=-m.dEi;
  turn(s,w,inv,-owed);return false;
 }
} barrier;
