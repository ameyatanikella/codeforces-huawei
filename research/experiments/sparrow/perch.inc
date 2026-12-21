// Learn the yield of asking for u -> v with both direct and repaired
// insertions. Use this information only in the proposal distribution.
struct Perch{
 struct Cell{float tried,kept,value;int age;};
 Cell table[505][505];
 int mode=0,stamp=0,u=0,v=0,period=0;
 long long count=0,attempts=0,good=0,retained=0,compete=0;
 int delay=0;double f=0,fade=0,raw=0,strength=0,novel=0;
 void init(){
  mode=atoi(envs("MODE","0"));
  strength=mode&1?.28:mode&2?1.75:.83;
  fade=mode&4?.35:mode&8?.973:.79;
  delay=mode&16?16384:mode&32?262144:65536;
  period=mode&64?14:mode&128?5:9;
 }
 void flip(){for(int i=0;i<N;i++)for(int j=0;j<i;j++)swap(table[i][j],table[j][i]);}
 void start(int t,double frac){f=frac;stamp=t/delay;}
 void clear(){u=-1;}
 Cell&get(int a,int b){
  auto&c=table[a][b];
  if(c.age!=stamp){
   float d=c.age+1==stamp?fade:c.age+2==stamp?fade*fade:.12;
   c.tried*=d;c.kept*=d;c.value*=d;c.age=stamp;
  }
  return c;
 }
 double estimate(int x,int y){
  auto&c=get(x,y);
  double rate=(c.kept+.21)/(c.tried+8.);
  double reward=(c.value+.10)/(c.tried+10.);
  double z=(mode&256)?48.*reward:(mode&512)?20.*rate:16.*rate+27.*reward;
  if(mode&1024)z=-z;
  if(mode&2048)z=0.;
  double coverage=(mode&4096?8.:mode&8192?-4.:3.7)/(4.+c.tried);
  return strength*(z+coverage);
 }
 int select(const State&s,int x,int item,uint64_t bits){
  ++count;
  int a=item&65535,b=s.at(s.pos[x]+1);
  if((bits>>60)<unsigned(period)){
   int k=tableQ[x][(bits>>23)&31];
   if(mode&16384){
    int n=PREFN[x];
    if(n)k=PREF[24*x+(((bits>>18&65535)*n)>>16)];
   }
   int q=k&65535;
   if(q!=x&&a!=q&&q!=b){
    ++compete;
    if(a==x||a==b||estimate(x,q)-estimate(x,a)>(double(bits>>9&1023)-511.5)*(.001953125))item=k;
   }
  }
  return item;
 }
 void begin(const State&s,int x,int y){
  u=x;v=y;attempts++;get(u,v).tried+=1.;
 }
 void reward(const State&s,const Move&m,double q,double unit){
  if(u<0)return;
  auto&c=table[u][v];++good;
  bool keep=s.at(s.pos[u]+1)==v;
  c.kept+=keep?1.:mode&32768?0.:.25;
  retained+=keep;
  double benefit=clamp(q/unit,-.3,.5);
  if(mode&65536)benefit=max(0.,benefit);
  if(mode&131072)benefit=.083;
  if(mode&262144)benefit+=.13*(min(m.b-m.a,m.c-m.b+1)>1);
  c.value+=benefit*(keep?1.:.66);raw+=benefit;
 }
 void show(){
  fprintf(stderr,"perch %lld %lld %lld %lld %lld %.4f\n",count,compete,attempts,good,retained,raw);
 }
} perch;
