// A simultaneous 5-cut move. Enumerate a small set of candidate links
// from one route. Permutation rank selects a valid rearrangement of four
// entire blocks or detects that those links cannot yield a path.
struct FiveCuts{
 struct Plan{int l[4],h[4];bool ok=false;} plans[120];
 FiveCuts(){
  int a[]={0,1,2,3,4};
  do{
   int key=0;
   for(int i=4;i;i--){
    int t=0;for(int j=0;j<i;j++)t+=a[j]<a[i];
    key=key*(i+1)+t;
   }
   auto&q=plans[key];int b[5];
   for(int i=0;i<5;i++)b[a[i]]=i;
   int head=0,len=0;
   while(len<4){
    int f=(b[head]+1)%5;
    if(a[f]==4)break;
    head=a[f]+1;
    q.l[len]=f;q.h[len++]=b[head];
   }
   q.ok=len==4;
  }while(next_permutation(a,a+5));
 }
 bool drive(State&s,WindowPenalty&w,RNG&r,double invT,double price,double pressure){
  int c[5],bk[505],pos[505],diff=0;
  int start=r.range(N-1);
  if(BADN&&r.range(16)<BIAS)start=s.pos[BADA[r.range(BADN)]];
  if(start>=N-1)return false;
  c[0]=start+1;
  double coin=coins[r.range(4096)]/invT,best=-1e5;
  double slope=.001*s.invQG;
  Move take;
  auto leaf=[&](int key,unsigned gain,unsigned loss){
   auto&h=plans[key];if(!h.ok)return;
   Move m;
   m.dGi=int(gain&524287)-int(loss&524287);
   m.dEi=int(gain>>19)-int(loss>>19);
   double merit=m.dGi*slope-m.dEi*.000002+coin;
   if(merit < -scal*CUT)return;
   m.a=c[h.l[0]];m.c=c[h.h[0]];
   for(int i=1;i<4;i++){m.a=min(m.a,c[h.l[i]]);m.c=max(m.c,c[h.h[i]]);}
   --m.c;
   ll o=s.PO[m.a],cost=0;
   for(int i=0;i<4;i++){
    int a=c[h.l[i]],d=c[h.h[i]];
    cost+=(o-s.PO[a])*(s.PP[d]-s.PP[a]);
    o+=s.PO[d]-s.PO[a];
   }
   m.dC=cost;
   int pay=-w.before(m);
   if(merit-cost*(price*INV_B)-pressure*pay<0)return;
   int at=m.a;
   auto no=[](int){return false;};
   if(!w.freeAll)for(int i=0;i<4;i++){
    int a=c[h.l[i]],d=c[h.h[i]];
    if(!w.run(a,d-1,at-a,pay,no))return;
    at+=d-a;
   }
   double f=deltaF(s,m,1,price)-pay*pressure+coin;
   if(f<=0)return;
   f+=NOISE*shock[r.next()&65535]/invT;
   if(f<=best)return;
   at=m.a;
   for(int i=0;i<4;i++){
    int a=c[h.l[i]],d=c[h.h[i]];
    for(int j=a;j<d;j++)pos[s.p[j]]=at++;
   }
   for(int k=m.a;k<=m.c;k++){
    int u=s.p[k];
    for(int v:pred[u])if(s.pos[v]>=m.a&&pos[v]>pos[u])return;
   }
   for(int k=m.a;k<=m.c;k++)bk[pos[s.p[k]]]=s.p[k];
   best=f;take=m;diff=pay;
  };
  auto walk=[&](auto&&self,int i,unsigned g,unsigned h,int code,int base)->void{
   int last=c[i-1],u=s.p[last-1],e=s.p[last];
   int num=min(PREFN[u],DEP);
   h+=junction[u][e];
   for(int t=0;t<num+EXTRA;t++){
    int b;
    if(t<num)b=s.pos[PREF[u*24+t]&65535];
    else{
     int a=t-num;
     if(a<2)b=last+(a?-coalBwd[u]:coalFwd[e]);
     else b=last+(a&1?-1:1)*(1+r.range(5));
    }
    if(b<=0||b>=N||abs(b-c[0])>SPAN)continue;
    int j=0,l=0;
    for(;j<i;j++){if(c[j]==b)break;l+=c[j]<b;}
    if(j<i)continue;
    unsigned gain=g+junction[u][s.p[b]];
    c[i]=b;
    if(i<4)self(self,i+1,gain,h,code+base*l,base*(i+1));
    else if(plans[code+base*l].ok){
     int z=s.p[b-1];
     leaf(code+base*l,gain+junction[z][s.p[c[0]]],h+junction[z][s.p[b]]);
    }
   }
  };
  walk(walk,1,0,0,0,1);
  if(best<-1e4)return false;
  copy(bk+take.a,bk+take.c+1,s.p.begin()+take.a);
  s.rebuild(take.a,take.c);s.cost+=take.dC;s.Gi+=take.dGi;s.Ei+=take.dEi;s.syncGE();
  w.update(s,take,diff);
  return true;
 }
};
