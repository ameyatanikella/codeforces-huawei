// For the open cut g try a directed triangle with two independently
// suggested new edges. Each third cut can be anywhere that leaves a
// single path. The same delta calculation then covers all three cases.
struct Triangle{
 int mode=0,w=0,h=0,reach=0;
 ll called=0,tries=0,sent=0,scored=0,accepted=0,descend=0,kept=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  w=mode&1?2:mode&2?5:3;
  h=mode&4?1:mode&8?5:3;
  reach=mode&16?14:mode&32?70:N;
 }
 void show(){fprintf(stderr,"triangle %lld %lld %lld %lld %lld %lld %lld\n",called,tries,sent,scored,accepted,descend,kept);}
 int list(const State&s,int g,Chronicle::Trio*buf,int n,int depth){
  int start=n;
  if((mode&64)&&prevDepth!=depth)return n;
  if((mode&128)&&prevDepth==depth)return n;
  if((mode&256)&&!chronicle.active)return n;
  if((mode&512)&&chronicle.active)return n;
  if((mode&1024)&&depth==0)return n;
  if((mode&2048)&&recent.count<8)return n;
  if((mode&32768))return n;
  ++called;
  auto add=[&](int i,int j,int k){
   ++tries;
   if(i<j?(k<i||k>j):(k>j&&k<i)){
    if(min(abs(i-k),abs(j-k))>reach)return;
    if((mode&4096)&&min({abs(i-j),abs(i-k),abs(j-k)})<3)return;
    int a=min(i,min(j,k)),c=max(i,max(j,k)),b=i+j+k-a-c;
    if(WindowPenalty::distance(s.p[a],a+c-b)>8||WindowPenalty::distance(s.p[b],a)>8)return;
    if((mode&8192)&&n-start>7)return;
    buf[n++]={i,j,k};
   }
  };
  int u=s.p[g-1],v=s.p[g];
  int left=min(w,PREFN[u]),right=min(h,nr[v]);
  if(!(mode&16384))for(int a=0;a<left;a++){
   int j=s.pos[PREF[24*u+a]&65535];
   if(j==g)continue;
   for(int b=0;b<right;b++)add(g,j,s.pos[invQ[v][b]]+1);
  }
  if(mode&65536)for(int a=0;a<left;a++){
   int j=s.pos[PREF[24*u+a]&65535];
   if(!j||j==g)continue;
   int y=s.p[j-1];
   for(int b=0;b<min(h,PREFN[y]);b++)add(g,j,s.pos[PREF[24*y+b]&65535]);
  }
  if(mode&131072)for(int b=0;b<right;b++){
   int i=1+s.pos[invQ[v][b]];
   if(i==N||i==g)continue;
   int x=s.p[i];
   for(int a=0;a<min(w,nr[x]);a++)add(i,g,1+s.pos[invQ[x][a]]);
  }
  if((mode&262144)&&recent.count>0){
   int t=chronicle.slot%recent.count;
   for(int a=0;a<left;a++){
    int j=s.pos[PREF[24*u+a]&65535];
    if(!j||j==g)continue;
    int y=s.p[j-1];
    for(int b=0;b<min(h,recent.count);b++){
     int v=recent.next[y][(b+t)%recent.count];
     if(v>=0)add(g,j,s.pos[v]);
    }
   }
  }
  sent+=n-start;
  return n;
 }
} triangle;
