 int which=atoi(envs("SPLIT","0")),addCuts=atoi(envs("EXTRA","150"));
 double selectNoise=atof(envs("TOSS",".042"));
 void subdivide(const State&s,RNG&rng,int left,int right,int&n,const double*val){
  if(!which)return;
  int maxAdd=min(M-2-n,addCuts),len=0;
  if(!maxAdd)return;
  int picks[505];double z[505];
  for(int a=left;a<right;){
   int b=a+1;while(b<right&&!brk[b-1])b++;
   int weak=-1;double low=1e6;
   for(int k=a+1;k<b;++k){
    double f=net.byArc[s.p[k-1]][s.p[k]];
    double price=res[s.p[k-1]]+bid[s.p[k]]-sv(s.p[k-1],s.p[k])*s.invQG+.002*rv(s.p[k-1],s.p[k]);
    double penalty=f-selectNoise*shock[rng.next()&65535];
    if(which==4)penalty=val[k];
    if(which==5)penalty-=.11*price/(.001+38*s.invQG);
    z[k]=penalty;
    if(penalty<low)weak=k,low=penalty;
    if(which==1)continue;
    if(which==2&&min(k-a,b-k)>1)continue;
    picks[len++]=k;
   }
   if(weak>=0&&which==1)picks[len++]=weak;
   a=b;
  }
  if(len>maxAdd){nth_element(picks,picks+maxAdd,picks+len,[&](int a,int b){return z[a]<z[b];});len=maxAdd;}
  for(int k=0;k<len;++k)brk[picks[k]-1]=1;
  n+=len;
 }
