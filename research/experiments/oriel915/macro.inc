// Keep the complete endpoint permutation of accepted chains. Re-run a
// permutation in either direction, on the current successors of its tails.
// Both absolute position and the lengths between cuts are allowed to drift.
struct Patterns {
 static constexpr int H=12,L=65536,W=8;
 struct Slot{
  int when,n;
  short x[H],y[H];
  unsigned char p[H],q[H];
  bool rev;
 };
 struct Row{
  unsigned at;
  int id[W];
  void add(int k){id[at++&(W-1)]=k;}
 } list[501][501];
 Slot ring[L];
 int head=0,minlen=4,limit=1,mode=1,trials=3;
 double start=.18,stop=.96,store=.06;
 bool recording=false,active=false;
 long long ask=0,proposed=0,replay=0,won=0,steps=0,eligible=0,exact=0;
 int cursor=0;
 void capture(const State&s,int dep,int*a,int*b){
  if(!recording)return;
  int t=(head+1)&(L-1);
  auto &h=ring[t];
  // A tail can occur repeatedly. Recover its original successor
  // from the earliest recorded rotation and its final one from s.
  int x[H],y[H],z[H],n=0;
  auto take=[&](int u,int old){
   if(u<0)return;
   int v=s.at(s.pos[u]+1);
   if(old==v)return;
   for(int j=0;j<n;j++)if(x[j]==u)return;
   if(n==H)return;
   x[n]=u;y[n]=old;z[n]=v;n++;
  };
  // Some early cuts are restored later. Mark them even when no
  // difference survives so an intermediate cut cannot replace them.
  int tails0[48],m=0;
  auto once=[&](int u,int old){
   for(int j=0;j<m;j++)if(tails0[j]==u)return;
   tails0[m++]=u;take(u,old);
  };
  for(int k=prevDepth;k>=dep;k--){
   for(int j=0;j<3;j++)once(tails[k][j],heads[k][(j+1)%3]);
  }
  for(int j=0;j<3;j++)once(a[j],b[j]);
  if(n<minlen||n>=H)return;
  int p[H];
  for(int j=0;j<n;j++){
   if(y[j]<0||z[j]<0)return;
   int k=0;while(k<n&&y[k]!=z[j])k++;
   if(k==n)return;
   p[j]=k;
  }
  h.when=head=1+head;h.n=n;h.rev=mirrored;
  for(int j=0;j<n;j++){
   h.x[j]=x[j];h.y[j]=y[j];h.p[j]=p[j];h.q[p[j]]=j;
   auto send=[&](int u,int v,int dir){
    if(mirrored)swap(u,v);
    list[u][v].add(2*head+dir);
   };
   send(x[j],y[j],0);send(x[j],z[j],1);
  }
 }
 bool perform(State&s,WindowPenalty&w,const Slot&h,int dir,double coin,double price,double pressure){
  ++proposed;
  bool rev=h.rev!=mirrored;
  const short *x=rev?h.y:h.x,*y=rev?h.x:h.y;
  const unsigned char *p=rev?h.q:h.p,*q=rev?h.p:h.q,*link=dir?q:p;
  int n=h.n;
  const int *path=s.p.data();
  int cuts[H],succ0[H],off=0;
  for(int i=0;i<n;i++){
   int k=cuts[i]=s.pos[x[i]]+1;
   if(k>=N)return false;
   succ0[i]=path[k];
   off+=succ0[i]!=y[dir?p[i]:i];
   if(off>limit)return false;
  }
  ++eligible;
  int ord[H],nxt[H];double extra=0;
  Move m;
  for(int i=0;i<n;i++){
   int a=x[i],b=succ0[i],c=succ0[link[i]];
   uint32_t j=junction[a][b],k=junction[a][c];
   m.dGi+=int(k&524287)-int(j&524287);m.dEi+=int(k>>19)-int(j>>19);
   if(relief.strength)extra+=relief.rebate[a][c]-relief.rebate[a][b];
   int z=i;
   while(z&&cuts[ord[z-1]]>cuts[i])ord[z]=ord[z-1],--z;
   ord[z]=i;
  }
  for(int i=1;i<n;i++)nxt[ord[i-1]]=ord[i];
  nxt[ord[n-1]]=-1;
  int top=ord[0],at=m.a=cuts[top];m.c=cuts[ord[n-1]]-1;
  ll po=s.PO[at];
  int diff=-w.before(m);
  auto ok=[](int){return false;};
  for(int i=1;i<n;i++){
   int id=link[top],to=nxt[id];if(to<0)return false;
   int l=cuts[id],r=cuts[to];
   if(!w.freeAll&&!w.run(l,r-1,at-l,diff,ok))return false;
   m.dC+=(po-s.PO[l])*(s.PP[r]-s.PP[l]);po+=s.PO[r]-s.PO[l];
   at+=r-l;top=to;
  }
  ++replay;
  double gain=coin+deltaF(s,m,1,price)+extra-pressure*diff;
  if(gain<=0||tide.avoid(s,m,gain))return false;
  int tmp[505],pos[505];
  top=ord[0];at=m.a;
  for(int i=1;i<n;i++){
   int id=link[top],to=nxt[id];
   for(int j=cuts[id];j<cuts[to];j++)pos[tmp[at]=path[j]]=at,++at;
   top=to;
  }
  for(int i=m.a;i<=m.c;i++)for(int v:succ[tmp[i]]){
   if(s.pos[v]<=m.c&&pos[v]<=i)return false;
  }
  copy(tmp+m.a,tmp+m.c+1,s.p.begin()+m.a);
  s.rebuild(m.a,m.c);
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  w.update(s,m,diff);
  won++;exact+=!off;steps+=n;return true;
 }
 bool attempt(State&s,WindowPenalty&w,RNG&rng,double th,double price,double pressure){
  ask++;
  int i=rng.range(N-1);
  if((mode&2)&&na&&(rng.next()&3))i=s.pos[activeChoices(rng)];
  if(i>=N-1)return false;
  int a=s.p[i],b=s.p[i+1];if(mirrored)swap(a,b);
  auto &row=list[a][b];
  int size=min(int(row.at),W);if(!size)return false;
  int j=rng.range(size);
  for(int k=0;k<min(size,trials);k++){
   int code=row.id[j];j=j+1==size?0:j+1;
   const Slot &h=ring[(code>>1)&(L-1)];
   if(h.when!=(code>>1)||head-h.when<6)continue;
   if(perform(s,w,h,code&1,th*coins[rng.next()&4095],price,pressure))return true;
  }
  return false;
 }
 int activeChoices(RNG&r)const{return ::active[r.range(na)];}
} patterns;
