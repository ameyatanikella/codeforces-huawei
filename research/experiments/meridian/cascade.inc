// An accepted chain is a small permutation of successors. Retain the
// whole permutation and its inverse, even if the surrounding order
// subsequently changes. The old links can be recovered from the three
// new cuts at each level in reverse cyclic order.
struct Cascade{
 struct Edit{
  short x[20],y[20],z[20],n;
  bool orientation;
 } pool[2048];
 int code=0,used=0,epoch=0,mark[505]{},back[505]{};
 int use[505]{},dst[505]{},inv[505]{},next[505]{};
 void init(int mode){code=mode;used=0;}
 void save(const State&s,const Move&h,int d){
  if((code&64)&&prevDepth-d<1)return;
  Edit e{};e.orientation=mirrored;
  ++epoch;
  int k=0;
  auto add=[&](int u,int v){
   if(u<0)u=N;
   if(mark[u]==epoch)return;
   mark[u]=epoch;
   if(k<20)e.x[k]=u,e.y[k]=v<0?N:v;
   ++k;
  };
  for(int r=prevDepth;r>=d;r--)for(int i=0;i<3;i++)
   add(tails[r][i],heads[r][(i+1)%3]);
  for(int a:{h.a,h.b,h.c+1})add(s.at(a-1),s.at(a));
  if(k>20)return;
  int size=0;
  for(int i=0;i<k;i++){
   int u=e.x[i],j=u==N?0:s.pos[u]+1;
   int v=j==h.a?h.b:j==h.b?h.c+1:j==h.c+1?h.a:j;
   int y=v==N?N:s.p[v];
   if(y==e.y[i])continue;
   e.x[size]=u;e.y[size]=e.y[i];e.z[size++]=y;
  }
  if(size<(code&128?3:4))return;
  e.n=size;
  pool[used++&2047]=e;
 }
 bool apply(State&s,WindowPenalty&w,RNG&rng,double invT,double price,double fee){
  if(used<8)return false;
  const Edit&e=pool[(used-1-rng.range(min(used,code&4?96:code&8?2048:512)))&2047];
  bool flip=e.orientation!=mirrored;
  bool undo=code&1?rng.next()&1:code&16;
  bool loose=(code&2)&&(!(code&32)||(rng.next()&1));
  ++epoch;
  int c[42],k=0,n=e.n;
  auto cut=[&](int u){return u==N?0:s.pos[u]+1;};
  auto incoming=[&](int v){return v==N?N:s.pos[v];};
  auto append=[&](int a,int b){
   c[k++]=a;
   mark[a]=epoch;use[b]=epoch;dst[a]=b;inv[b]=a;
  };
  const auto before=undo?e.z:e.y,after=undo?e.y:e.z;
  if(loose)for(int i=0;i<n;i++)back[before[i]]=i;
  for(int i=0;i<n;i++){
   int j=loose?back[after[i]]:i;
   int a=flip?cut(before[j]):cut(e.x[i]),b=flip?incoming(e.x[i]):incoming(after[i]);
   if(loose)b=flip?cut(before[i]):cut(e.x[j]);
   if(a!=b)append(a,b);
  }
  int orig=k;
  if(orig<2)return false;
  // Alternating paths make the new head set equal the old one.
  // Each missing target frees exactly one otherwise unused head.
  for(int i=0;i<orig;i++){
   int a=c[i],b=dst[a];
   if(mark[b]==epoch)continue;
   while(use[a]==epoch)a=inv[a];
   append(b,a);
  }
  if(k<3)return false;
  Move m;
  double bonus=0;
  for(int i=0;i<k;i++){
   int a=c[i],b=dst[a],u=a?s.p[a-1]:N,v=b==N?N:s.p[b],old=a==N?N:s.p[a];
   if(u==v)return false;
   unsigned h=junction[u][v],l=junction[u][old];
   m.dGi+=int(h&524287)-int(l&524287);m.dEi+=int(h>>19)-int(l>>19);
   if(relief.strength)bonus+=relief.rebate[u][v]-relief.rebate[u][old];
  }
  sort(c,c+k);
  for(int i=1;i<k;i++)next[c[i-1]]=c[i];
  int l=c[0],r=c[k-1],x=l;
  ll po=s.PO[l];
  for(int i=1;i<k;i++){
   int a=dst[x];
   if(a==r)return false;
   x=next[a];
   m.dC+=(po-s.PO[a])*(s.PP[x]-s.PP[a]);
   po+=s.PO[x]-s.PO[a];
  }
  if(dst[x]!=r||s.cost+m.dC>B)return false;
  double extra=code&256?0.:coins[rng.next()&4095]/invT;
  double gain=deltaF(s,m,1,price)+bonus+extra;
  int diff=w.total?w.prefix[l]-w.prefix[r]:0;
  if(gain<=fee*diff||tide.avoid(s,m,gain))return false;
  auto bad=[&](int d){return gain<=fee*d;};
  int buf[505],pos[505],at=l;
  x=l;
  for(int i=1;i<k;i++){
   int a=dst[x];
   x=next[a];
   if(!w.freeAll&&!w.run(a,x-1,at-a,diff,bad))return false;
   for(int q=a;q<x;q++)buf[at]=s.p[q],pos[s.p[q]]=at++;
  }
  if(gain<=fee*diff)return false;
  for(int q=l;q<r;q++){
   int u=buf[q];
   if(s.pos[u]>=q)continue;
   for(int v:succ[u])if(s.pos[v]<r&&pos[v]<q)return false;
  }
  for(int q=l;q<r;q++){
   int u=buf[q];
   if(s.pos[u]<=q)continue;
   for(int v:pred[u])if(s.pos[v]>=l&&pos[v]>q)return false;
  }
  copy(buf+l,buf+r,s.p.begin()+l);
  s.cost+=m.dC;s.Gi+=m.dGi;s.Ei+=m.dEi;s.syncGE();
  s.rebuild(l,r-1);
  m.a=l;m.c=r-1;
  w.update(s,m,diff);tide.record(s);
  if(!w.total)offerBest(s);
  return true;
 }
} cascade;
