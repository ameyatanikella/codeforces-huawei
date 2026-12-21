// Mark a cut by the commutative hash of jobs emitted before it.
// The cache is only a novelty estimate for controlling exploration.
struct Breadth{
 unsigned last[505]={},seen[1<<16]={},prev[505][4]={};int now=0;
 double mass[10][9]={};
 double blend=atof(envs("DIFF",".55")),short0=atof(envs("REL","1.1")),a=atof(envs("A","1.0")),b=atof(envs("B","1.0")),c=atof(envs("C",".0"));
 int mode=atoi(envs("KEY","0"));
 double update(const State&s,double frac,double ratio,double goal,double temp,double prs,double acc){
  int fresh=0,unique=0,moved=0;
  unsigned k=0;
  for(int i=0;i<N;i++){
   int u=s.p[i];k^=net.key[u];
   unsigned&x=last[i];moved+=x!=k;x=k;
   unsigned*o=prev[i];fresh+=k!=o[0]&&k!=o[1]&&k!=o[2]&&k!=o[3];o[now&3]=k;
   unsigned&h=seen[(k*2602763157u)>>16];unique+=k!=h;h=k;
  }
  now++;
  double z=goal/N;
  auto&m=mass[min(9,int(frac*10))];
  m[0]++;m[1]+=z;m[2]+=z*ratio;m[3]+=moved/double(N);m[4]+=fresh/double(N);m[5]+=unique/double(N);
  m[6]+=prs;m[7]+=temp;m[8]+=acc;
  if(!mode||now<8)return ratio;
  double f=mode==1?moved:mode==2?fresh:unique;
  double q=min(.95,a*pow(z,b)+c);
  return ratio*(1.-blend)+blend*f/(.5+N*q);
 }
 void print(){
  for(int k=0;k<10;k++)if(mass[k][0]){
   fprintf(stderr,"CUTS %d",k);
   for(int j=1;j<9;j++)fprintf(stderr," %.6f",mass[k][j]/mass[k][0]);
   fprintf(stderr,"\n");
  }
 }
} breadth0;
