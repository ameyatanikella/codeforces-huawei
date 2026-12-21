// Lower bounds from pair orientations, rank windows and accumulated output.
struct Ordinal {
 struct Arc{int a,b;double val;};
 vector<Arc> dag;
 int rounds=atoi(envs("ORDSTEPS","15"));
 double step=atof(envs("ORDRATE","1")),relax=atof(envs("ORDDAG","1"));
 double position=atof(envs("ORDRANK","1")),blend=atof(envs("ORDBLEND","1"));
 double share=atof(envs("ORDCHARGE","1"));
 double p[505],q[505],h[505],o[505],scale;
 signed char edge[505][505];
 double lower,first,spent;
 // For a free pair this is the cost of putting i before j minus j before i.
 double delta(int i,int j)const{return o[i]*p[j]-o[j]*p[i]+h[j]-h[i];}
 ll effective(int v,int u)const{
  double raw=O[v]*PIN[u]-O[u]*PIN[v];
  return llround(raw+blend*(scale*(delta(v,u)-share*h[u])-raw));
 }
 void init(){
  double begin=elapsed();
  double out=0,in=0;
  dag.clear();
  for(int i=0;i<N;i++)out+=O[i],in+=PIN[i];
  out=max(out/N,1.);in=max(in/N,1.);scale=out*in;
  for(int i=0;i<N;i++){
   o[i]=O[i]/out;p[i]=PIN[i]/in;h[i]=0;
   for(int j:succ[i])dag.push_back({i,j,0});
   for(int j=0;j<i;j++){
    int z=isAnc(j,i)||hi[i]<=lo[j]?1:isAnc(i,j)||hi[j]<=lo[i]?-1:0;
    edge[i][j]=z;edge[j][i]=-z;
   }
  }
  lower=-1e100;
  double bp[505],bh[505];vector<Arc>best;
  for(int run=0;run<=rounds;run++){
   double before[505]={},count[505]={},cost=0;
   for(auto e:dag)cost+=e.val*o[e.a];
   double smooth=.9/(1.+run*.23);
   for(int i=0;i<N;i++){
    cost-=h[i]*(h[i]>=0?hi[i]:lo[i]);
    for(int j=0;j<i;j++){
     double d=delta(i,j);
     int r=edge[i][j];
     cost+=o[j]*p[i]+h[i]+(r?(r>0?d:0.):min(0.,d));
     double x=r?double(r>0):clamp(.5-d/smooth,0.,1.);
     count[j]+=x;before[j]+=x*o[i];
     count[i]+=1-x;before[i]+=(1-x)*o[j];
    }
   }
   if(!run)first=cost;
   if(cost>lower){
    lower=cost;best=dag;copy_n(p,N,bp);copy_n(h,N,bh);
   }
   if(run==rounds)break;
   double rate=step/(N*(1.+.12*run));
   for(int i=0;i<N;i++){
    double d=h[i]+rate*position*count[i];
    h[i]=d-clamp(d,rate*position*lo[i],rate*position*hi[i]);
   }
   for(auto&e:dag){
    int i=e.a,j=e.b;
    double z=rate*relax*(before[i]+o[i]-before[j])/(max(succ[i].size()+pred[i].size(),succ[j].size()+pred[j].size())+.1);
    z=max(-e.val,z);e.val+=z;p[i]+=z;p[j]-=z;
   }
  }
  copy_n(bp,N,p);copy_n(bh,N,h);dag.swap(best);
  spent=elapsed()-begin;
 }
} ordinal;
