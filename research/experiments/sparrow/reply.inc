// Remember how a weak adjacency was repaired in an accepted chain.
// A reply specifies both desired endpoint links. Their previous positions
// may have changed, so reconstruct the three cuts in the live route.
struct Reply{
 int mode=0,life=0,origin=0;
 struct Way{short a,b;int when;};
 struct Ring{Way way[4];};
 Ring mem[505][505];
 struct Trial{short i,j,x,y;};
 struct Cell{unsigned key;int when;float room;};
 Cell saved[65536];
 long long query=0,repeat=0,omit=0,reuse=0,put=0,nodes=0,extra=0,finish=0,wins=0;
 void init(){mode=atoi(envs("MODE","0"));life=mode&1?38:mode&2?4800:420;origin=tide.at;}
 unsigned mark(const State&s,const Move&m)const{
  int a=m.a,b=m.b,c=m.c+1;
  unsigned x=s.p[a]*509+s.p[b],y=s.p[c-1]*509+s.p[b-1];
  unsigned z=(s.at(a-1)+1)*509+s.at(c)+1;
  if(mode&32)y=z=0;
  if(mode&64)z=0;
  return (x*0x9137bc35u+y*0x9e3779b9u+z*0xa92d143du);
 }
 bool permit(const State&s,const Move&m,double room,int depth) {
  if(!(mode&4)||(!(mode&8)&&depth!=prevDepth))return true;
  ++query;
  unsigned k=mark(s,m);auto &x=saved[k>>16];
  if(x.when>=origin&&x.key==k&&tide.at-x.when<life){
   ++repeat;
   if((mode&16)||room<=x.room+((mode&128)?.073:0)*scal){
    ++omit;return false;
   }
  }
  return true;
 }
 void failed(const State&s,const Move&m,double room,int depth){
  if(!(mode&4)||(!(mode&8)&&depth!=prevDepth))return;
  unsigned k=mark(s,m);saved[k>>16]={k,tide.at,float(room)};
 }
 // Called before applying a rotation that contains this gap.
 Trial record(const State&s,const Move&m,int g){
  int l=m.a,c=m.b,h=m.c+1;
  int before=g==l?h:g==c?l:c,after=g==l?c:g==c?h:l;
  int a=s.p[g-1],b=s.p[g],x=s.at(before-1),y=s.at(after);
  return {(short)a,(short)b,(short)x,(short)y};
 }
 void write(Trial u){
  if(!(mode&256))return;
  if(mirrored)swap(u.i,u.j),swap(u.x,u.y);
  auto &h=mem[u.i][u.j];
  int n=mode&512?1:mode&1024?4:2;
  int k=0;
  while(k<n-1&&(h.way[k].a!=u.x||h.way[k].b!=u.y))k++;
  for(;k;k--)h.way[k]=h.way[k-1];
  h.way[0]={u.x,u.y,tide.at};put++;
 }
 int entries(const State&s,int g,Chronicle::Trio*opt,int tc){
  ++nodes;
  if(!(mode&256))return tc;
  int a=s.p[g-1],b=s.p[g];
  auto &h=mirrored?mem[b][a]:mem[a][b];
  int n=mode&512?1:mode&1024?4:2;
  int size=tc;
  for(int v=0;v<n;v++){
   auto q=h.way[v];
   if(!q.when||((mode&2048)&&tide.at-q.when>life))break;
   int x=q.a,y=q.b;if(mirrored)swap(x,y);
   int i=x<0?0:s.pos[x]+1,j=y<0?N:s.pos[y];
   if(i==g||j==g)continue;
   auto add=[&](int p,int q,int k){
    if(p==q||p==q+1||p<1||q>=N||k<0||k>N||tc>=60)return;
    if(p<q?(p<k&&k<q):(k<=q||k>=p))return;
    if(k==q||k==p)return;
    opt[tc++]={p,q,k};
   };
   if(j<N)add(g,j,i);
   else if(i>0)add(i,g,j);
   if(mode&4096){
    if(i>0){add(i,g,g+1);add(i,g,i-1);}
    if(j<N){add(g,j,g-1);add(g,j,j+1);}
   }
  }
  reuse+=size<tc;extra+=tc-size;
  return tc;
 }
 void show(long it,long accepted){
  fprintf(stderr,"reply %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",it,accepted,nodes,query,repeat,omit,reuse,extra,put,finish,wins);
 }
} reply;
