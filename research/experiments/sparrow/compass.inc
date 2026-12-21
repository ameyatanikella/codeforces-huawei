// Choose one guide for several thousand trials, and sample places where the
// walk differs from that guide. The small agreement reward then expires.
struct Compass{
 int mode=0,n=0,at=0,until=0,step=0,phase=0,nextPick=0;
 int ref=-1,head[505],tail[505],alt[505];
 double strength=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  n=0;step=mode&1?4096:mode&2?65536:16384;
  ref=-1;nextPick=0;strength=0.;
 }
 void set(const State&s,RNG&r,int it,double f,double invT,double unit){
  if(f<(mode&4?.16:mode&8?.63:.37)||f>.955||recent.count<6||it<nextPick)return;
  phase++;nextPick=it+step;at=it;
  if(mode&16&&phase%2==1){n=0;strength=0;return;}
  ref=r.range(recent.count);
  if(mode&32)ref=recent.count-1-r.range(4);
  if(mode&64&&recent.count==16)ref=r.range(6);
  if((mode&128)&&!BEST.p.empty()&&((mode&256)||r.range(3)==0)){
   ref=-1;
   for(int k=0;k<N;k++)head[BEST.p[k]]=k+1<N?BEST.p[k+1]:N;
   head[N]=BEST.p[0];
  }else{
   int sum=0;
   for(int u=0;u<N;u++){
    int v=recent.next[u][ref];
    head[u]=v==-1?N:v;
    if(v>=0)sum+=v;
   }
   head[N]=N*(N-1)/2-sum;
  }
  n=0;
  for(int u=0;u<=N;u++){
   int v=head[u];tail[v]=u;
   if(u<N&&v<N&&s.pos[u]+1!=s.pos[v])alt[n++]=u;
  }
  if(n<2)n=0;
  double a=mode&512?.14:mode&1024?.85:.38;
  if(mode&2048)a=-.25;
  if(mode&4096)a=0;
  strength=n?a*min(.17*unit,1./invT):0.;
 }
 void pulse(int it){
  if(mode&8192&&it-at>=step/2)strength=0;
  if(it>=nextPick)strength=0,n=0;
 }
 int bias(uint64_t x)const{
  return n&&int(x>>32&15)<(mode&16384?13:mode&32768?3:7);
 }
 int key(int k)const{return alt[(unsigned(k)*n)>>16];}
 inline double local(int x,int y,int z,int A,int B,int C)const{
  int i=head[x],j=head[y],k=head[z];
  return strength*((i==B)+(j==C)+(k==A)-(i==A)-(j==B)-(k==C));
 }
 inline double add(const State&s,const Move&m)const{
  if(!strength||m.type)return 0;
  return local(m.a?s.p[m.a-1]:N,s.p[m.b-1],s.p[m.c],s.p[m.a],s.p[m.b],m.c+1<N?s.p[m.c+1]:N);
 }
} compass;
