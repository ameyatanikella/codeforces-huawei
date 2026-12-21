// Independent reference enumerates all cut masks and recomputes every segment.
#define USE_DRIVER
#include "../v36/audit36.cpp"
int main(){
 T_START=chrono::steady_clock::now();
 int orders=0; long long masks=0;
 for(int k=0;k<320;k++){
  State s=generateCase(4+randomBits.range(10),k,k%4==1);
  B=s.cost+100;INV_B=1./B;
  double scale=.001+40*s.invQG;
  double ev[505],tmp[505],threshold;
  for(int i=0;i<N-1;++i)ev[i]=tmp[i]=sv(s.p[i],s.p[i+1])*s.invQG-.002*rv(s.p[i],s.p[i+1]);
  sort(tmp,tmp+N-1);threshold=tmp[(N-1)*58/100];
  auto &q=parts48; q.solve(s,ev,threshold,randomBits);
  double cost[17][17];int width=q.width;
  for(int a=0;a<N;a++)for(int b=a+1;b<=N;b++){
   double z=q.noise[a],pos=0,neg=0;
   int l=width,r=width,w=0;
   for(int i=a;i<b;i++){
    int x=s.p[i];
    if(i>a)z+=(ev[i-1]-threshold)/scale+q.join;
    int len=0;ll t=0;
    for(int j=0;j<N;j++)if(abs(i-j)<=width){
     ++len;int y=s.p[j];t+=O[y]*PIN[x]-O[x]*PIN[y];
    }
    double f=clamp((double)t*width*INV_B/len/scale,-2.,2.);
    if(f>0)pos+=f;else neg-=f;
    int llow=max(lo[x],i-width),high=min(hi[x],i+width);
    l=min(l,i-llow);r=min(r,high-i);
    for(int y:pred[x])llow=max(llow,s.pos[y]+1);
    for(int y:succ[x])high=min(high,s.pos[y]-1);
    w+=high-llow;
   }
   cost[a][b]=z-q.rate*min(pos,neg)-q.win*max(0,w-(l+r)*(b-a))/width;
  }
  double mx=-1.e20;
  for(int m=0;m<(1<<(N-1));m++){
   double g=0;int a=0;
   for(int i=1;i<=N;i++)if(i==N||(m&(1<<(i-1))))g+=cost[a][i],a=i;
   mx=max(mx,g);masks++;
  }
  double g=0;
  for(int i=0;i<N;){
   int last=i+coalFwd[s.p[i]];
   assert(last>i&&last<=N);
   for(int k=i;k<last;k++)assert(coalFwd[s.p[k]]==last-k&&coalBwd[s.p[k]]==k-i+1);
   g+=cost[i][last];i=last;
  }
  assert(abs(g-mx)<1.e-10);orders++;
 }
 printf("Exhaustive partition oracle matched %d optimal partitions over %lld cut masks.\n",orders,masks);
}
