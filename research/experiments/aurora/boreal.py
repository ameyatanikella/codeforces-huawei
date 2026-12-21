exec((Path(__file__).parent/'drift.py').read_text())
# Couple exact displacement at several delays instead of one noisy delayed sample.
a=s.index('struct Drift{')
b=s.index('static void anneal(',a)
s=s[:a]+'''
struct Drift{
 short edge[64][505],position[64][505];
 int at=0;
 double ema=-1;
 double reach=atof(envs("REACH",".36")),location=atof(envs("LOC","0.")),glass=atof(envs("GLASS","0."));
 double observe(const State&s,int n,double goal,int changed,double target,double alpha,double mobile){
  int periods[3]={n/4,n,2*n};
  int diff[3]={},far[3]={};
  double info=0.;
  for(int i=0;i<N;i++){
   int u=s.p[i],v=s.at(i+1);
   for(int j=0;j<3;j++){
    int k=(at+64-periods[j])&63;
    diff[j]+=edge[k][u]!=v;far[j]+=min(24,abs(position[k][u]-i));
   }
   edge[at&63][u]=v;position[at&63][u]=i;
  }
  if(++at<=2*n)return 1.;
  double eps=.04*N;
  for(int i=0;i<3;i++){
   double expected=N*(1.-exp(-target*8192*periods[i]*reach/N));
   double net=diff[i]+location*(far[i]/18.-diff[i]);
   info+=log(clamp((net+eps)/(expected+eps),.2,3.))*(i==0?.2:i==1?.45:.35);
  }
  double rel=exp(info)*(goal+eps)/(changed+eps);
  if(ema<0)ema=rel;
  ema+=.23*(rel-ema);
  return pow(clamp(ema,.35,2.5),alpha);
 }
} drift;
'''+s[b:]
change('atof(envs("SENS",".65"))','atof(envs("SENS",".86"))')
change('atof(envs("GOAL","1."))','atof(envs("GOAL","1.1"))')
change('atoi(envs("TAU","8"))','atoi(envs("TAU","15"))')
