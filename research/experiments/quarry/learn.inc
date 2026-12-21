struct Critic {
 float reward[505][505]={};
 short last[505][505]={};
 int stamp=0;
 double coef=atof(envs("LEARN","1.4")),pop=atof(envs("PERSIST","0"));
 double eval[32];
 void teach(const State&s,const WindowPenalty&w,int count,const short (*archive)[505],double scale){
  if(!count)return;
  eval[(count-1)&31]=s.F()-.04*w.total*scale;
  if(count%32)return;
  double avg=accumulate(eval,eval+32,0.)/32.,var=0.;
  for(double f:eval)var+=(f-avg)*(f-avg);
  double z=1./sqrt(var/32+.000001*scale*scale);
  ++stamp;
  static double score[505][505];
  static int freq[505][505];
  for(int j=0;j<32;j++){
   const short*r=archive[count-32+j];
   double gain=clamp((eval[j]-avg)*z,-2.,2.);
   for(int i=1;i<N;i++){int a=r[i-1],b=r[i];score[a][b]+=gain;freq[a][b]++;}
  }
  for(int j=0;j<32;j++){
   const short*r=archive[count-32+j];
   for(int i=1;i<N;i++){
    int a=r[i-1],b=r[i],h=freq[a][b];
    if(!h)continue;
    double value=coef*score[a][b]/(h+3.)+pop*h/32.;
    reward[a][b]=(last[a][b]+5>stamp?.71*reward[a][b]:0)+value;
    freq[a][b]=0;score[a][b]=0;last[a][b]=stamp;
   }
  }
 }
} critic;
