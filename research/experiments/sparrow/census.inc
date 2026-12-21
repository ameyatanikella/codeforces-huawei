// A mask of snapshots for each directed edge, including open ends.
// Store an epoch in the upper half so a rewrite needs O(N * 16) time.
// When a move has the same two exterior partners in more than one
// snapshot, scan only the first representative of each partner.
struct Chronicle{
 int parent[505][16],slot=0;bool active=false;
 int mode=0;
 unsigned stamp=0,book[505][505]{};
 ll roots=0,saved=0,extra=0,fallback=0,audits=0;
 unsigned bits(int a,int b)const{
  unsigned h=book[a<0?N:a][b<0?N:b];
  return (h>>16)==stamp?(h&65535u):0;
 }
 void put(int u,int v,int t){
  auto&x=book[u<0?N:u][v<0?N:v];
  x=(stamp<<16)|bits(u,v)|(1u<<t);
 }
 void index(){
  if(++stamp==65536u){memset(book,0,sizeof book);stamp=1;}
  for(int u=0;u<N;u++)fill_n(parent[u],16,-1);
  for(int u=0;u<N;u++)for(int t=0;t<recent.count;t++){
   int v=recent.next[u][t];if(v>=0)parent[v][t]=u;
   put(u,v,t);
  }
  for(int v=0;v<N;v++)for(int t=0;t<recent.count;t++)if(parent[v][t]<0)put(-1,v,t);
 }
 struct Trio{int i,j,k;};
 int moves(const State&s,int g,Trio *dest,int opt){
  if((!active&&!(mode&4))||recent.count<4)return 0;
  int u=s.p[g-1],v=s.p[g],m=0,l=0,r=0,old[4],out[4];
  if(++slot>=recent.count)slot=0;
  unsigned x=((1u<<recent.count)-1)&~bits(u,v),y=x;
  int each=(mode&2)?3:(mode&8)?1:(mode&16)?4:2;
  if(!active&&(mode&32))each=1;
  auto send=[&](int i,int j,int k){
   if(i<j?(k<i||k>j):(k>j&&k<i))dest[m++]={i,j,k};
  };
  auto add=[&](int i,int j,int pos){
   int a=s.p[i-1],b=s.p[j];
   int h=max(0,i-coalBwd[a]),k=min(N,j+coalFwd[b]);
   if(mode&64){
    h=i-1;k=j+1;
    while(h>0&&recent.next[s.p[h-1]][pos]==s.p[h]&&i-h<16)h--;
    while(k<N&&recent.next[s.p[k-1]][pos]==s.p[k]&&k-j<16)k++;
   }
   if(!(mode&128)){send(i,j,k);send(i,j,h);}
  };
  ++roots;
  while(x|y){
   unsigned mask=x|y,q=mask>>slot;
   int t=q?slot+__builtin_ctz(q):__builtin_ctz(mask);
   int a=parent[v][t],b=recent.next[u][t];
   unsigned left=bits(a,v),right=bits(u,b);
   if((mode&32768)&&(!(left&(1u<<t))||!(right&(1u<<t))||a==u||b==v))abort();
   bool p=(x>>t&1)&&a!=-1,h=(y>>t&1)&&b!=-1;
   x&=~left;y&=~right;
   int i=a<0?-1:s.pos[a]+1,j=b<0?-1:s.pos[b];
   if((p||h)&&a>=0&&b>=0)send(g,j,i);
   if(p){old[l++]=a;add(i,g,t);}
   if(h){out[r++]=b;add(g,j,t);}
   if(l>=each)x=0;
   if(r>=each)y=0;
  }
  saved+=m;
  int begin=m;
  if(mode&1){
   for(int i=0;i<l;i++)for(int j=0;j<r;j++){
    int a=old[i],b=out[j];
    if(bits(a,v)&bits(u,b))continue;
    if((mode&256)&&!bits(s.at(s.pos[b]-1),s.at(s.pos[a]+1)))continue;
    send(g,s.pos[b],s.pos[a]+1);
   }
  }
  extra+=m-begin;
  if(!active)fallback+=m;
  if((mode&32768)&&m){
   if(m>48)abort();
   for(int t=0;t<m;t++){
    auto [i,j,k]=dest[t];
    if(i<1||i>N||j<0||j>=N||k<0||k>N||(i!=g&&j!=g))abort();
    if(i<j?!(k<i||k>j):!(k>j&&k<i))abort();
    if(!bits(s.at(i-1),s.at(j)))abort();
    ++audits;
   }
  }
  return m;
 }
 void show(){fprintf(stderr,"census %lld %lld %lld %lld %lld\n",roots,saved,extra,fallback,audits);}
} chronicle;
