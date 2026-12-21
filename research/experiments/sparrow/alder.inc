// Carry a single backup selection along the descending path. Keep its
// depth, not a copy of the route. Unwinding through that exact depth
// supplies the correct positions and allowances. Never admit a child
// under these ordering prices.
struct Alder{
 int mode=0,keep=-1,bestSeen=-1,n=0;
 double high=0,coef=0,cross=0,age=0,late=0;
 long long roots=0,found=0,used=0,success=0,alternate=0,alternated=0;
 long long shared=0,match=0,cached=0,saved=0,choices=0;
 bool stress=false;
 void init(){
  mode=atoi(envs("MODE","0"));
  coef=mode&1?0.:mode&2?1.:mode&4?1.4:.68;
  cross=mode&8?0.:mode&16?.17:mode&32?-.09:.066;
  age=mode&64?-.05:mode&128?.05:mode&256?.36:0.;
  stress=mode&16777216;
 }
 void begin(){
  roots++;n=0;keep=-1;bestSeen=-1;high=-1.e30;
 }
 void nominate(const State&s,const WindowPenalty&w,const Move&a,const Move&b,double primary,double second,double budget,int depth){
  if(!mode)return;
  int common=0,edges=0;
  int pos[3]={a.a,a.b,a.c+1},alt[3]={b.a,b.b,b.c+1};
  for(int j=0;j<3;j++)for(int k=0;k<3;k++)if(pos[j]==alt[k]){
   ++common;edges+=(pos[(j+1)%3]==alt[(k+1)%3]);
  }
  ++found;n++;shared+=common>1;match+=edges;
  auto id=memo.mark(s,b);
  auto&cell=memo.saved[id>>16];
  bool hit=cell.when&&cell.key==id&&tide.at-cell.when<4800&&budget<=cell.room+.024*scal;
  cached+=hit;
  if(stress){
   int ll0=0,both=0;
   for(int j=0;j<3;j++){
    int u=s.at(pos[j]-1),v=s.at(pos[(j+1)%3]);
    for(int k=0;k<3;k++)if(u==s.at(alt[k]-1)){
     ++both;ll0+=v==s.at(alt[(k+1)%3]);
    }
   }
   if(common!=both||ll0!=edges||common<1||common>=3)abort();
  }
  double gap=(second-coef*primary)/scal;
  double score=gap-cross*(edges+.25*(common-1))+age*(prevDepth-depth);
  if(!(mode&512)&&hit)score-=1.8;
  if(mode&1024)score=-depth;
  if(mode&2048)score=depth;
  if(mode&4096)score-=.18*abs(prevDepth-2-depth);
  if(mode&8192)score-=.6*int((b.c-b.a)>N/3);
  if(mode&16384)score+=.15*double(w.total==0)*(b.b-b.a==1||b.c==b.b);
  if(mode&32768)score-=.16*int((b.a==a.a)+(b.b==a.b)+(b.c==a.c)>=2);
  bestSeen=depth;
  if(score>=high){high=score;keep=depth;}
 }
 bool use(int depth){
  if(!mode)return true;
  if(keep!=depth)return false;
  ++choices;
  if((mode&65536)&&high<-.07)return false;
  if((mode&131072)&&high<-.21)return false;
  if((mode&262144)&&high<(.08-.26*late))return false;
  if((mode&524288)&&n<2)return false;
  alternate+=(keep!=bestSeen);used++;saved+=prevDepth-keep;
  return true;
 }
 void paid(){
  success++;
  alternated+=keep!=bestSeen;
 }
 void show(long it,long ac){
  fprintf(stderr,"alder %d %ld %ld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld %lld\n",mode,it,ac,roots,found,shared,match,cached,choices,used,success,alternate,alternated,saved);
 }
} alder;
