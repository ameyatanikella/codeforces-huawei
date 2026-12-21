exec(open('core.py').read())
pre('static inline bool quick(','''// Factor a rotation into switching the destination and closing the gap
// at the source. Estimate the open tail by its assignment potential.
static int takeF[505],takeB[505],keepN,takeQ,takeT;
static double biasK;
static void trainPull(const State&s){
 auto a=[&](int i,int j){return i<0||j>=N?0.:sv(s.p[i],s.p[j])*s.invQG-.002*rv(s.p[i],s.p[j]);};
 for(int i=0;i<N;i++){
  double best=-1,back=-1;
  int u=s.p[i];
  takeF[u]=takeB[u]=1;
  for(int r=1;r<=keepN;++r){
   int j=i+r-1,k=i-r+1;
   if(j<N){
    double h=a(i-1,j+1)-a(j,j+1)+res[s.p[j]]-r*biasK*scalX;
    if(h>best)best=h,takeF[u]=r;
   }
   if(k>=0){
    double h=a(k-1,i+1)-a(k-1,k)+bid[s.p[k]]-r*biasK*scalX;
    if(h>back)back=h,takeB[u]=r;
   }
  }
 }
}'''.replace('scalX','(.001+38*s.invQG)'))
pre(' const double lose=2.4;', ''' keepN=atoi(envs("DEP","8"));takeQ=atoi(envs("Q","3"));takeT=atoi(envs("MODE","1"));biasK=atof(envs("RATE",".04"));''')
rep('    if((iters&8191)==0)updateCoalitions(s,rng);','    if((iters&8191)==0){updateCoalitions(s,rng);trainPull(s);}')
rep(' if(((r>>43)&7)<3)gap=side?coalFwd[v]:coalBwd[u];', ''' if(((r>>43)&7)<3)gap=side?coalFwd[v]:coalBwd[u];
 else if(int((r>>43)&7)<3+takeQ)gap=side?takeF[v]:takeB[u];''')
rep('    int a=min(i,j),b=max(i,j),k;', '''    if(takeT&&(len>1||takeT==2))len=side?(j<N?takeF[s.p[j]]:1):(i?takeB[s.p[i-1]]:1);
    int a=min(i,j),b=max(i,j),k;''')
rep(' nextK=30;stepK=5;', ' nextK=atoi(envs("NK","30"));stepK=5;')
put("lab.cpp")
