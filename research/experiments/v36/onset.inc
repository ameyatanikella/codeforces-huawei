// A sample tracks novelty among actual successor changes. The one-way
// transition expands the neighborhood when turnover ceases to add options.
struct Flow{
 uint64_t known[505][8]={};
 int16_t prev[505]={},place[505]={};
 int periods=0;
 double turn=1.,nov=1.,response=1.,switched=-1.;
 int style=atoi(envs("DYNAMIC","1"));
 double level=atof(envs("GOAL",".07")),start=atof(envs("FIRST",".18")),last=atof(envs("LAST",".49"));
 double travel=atof(envs("TRAVEL","0")),idle=atof(envs("STATIC",".469")),average=atof(envs("SMOOTH",".20"));
 void observe(const State&s,double fraction){
  int dif=0,add=0,dist=0;
  for(int k=0;k<N;k++){
   int u=s.p[k],v=k==N-1?N:s.p[k+1];
   uint64_t &row=known[u][v/64],h=1ULL<<(v&63);
   dif+=v!=prev[u];add+=!(row&h);row|=h;
   dist+=min(12,abs(place[u]-k));
   place[u]=k;prev[u]=v;
  }
  if(++periods==1)return;
  double z=dif+.03*N;
  turn+=average*(double(dif)/N-turn);
  nov+=average*(add/z-nov);
  double movement=clamp(dist/(9.*z)-(1.23-.46*fraction),-.55,.55);
  response=exp(travel*.75*movement);
  double detect=style==2?turn:style==3?sqrt(nov*turn):nov;
  if(style&&switched<0&&fraction>=start&&(detect<level||fraction>=last)){
   switched=fraction;origin=fraction;
  }
 }
};
