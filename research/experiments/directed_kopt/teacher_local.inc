// LAB ONLY. On synthetic instances the test driver can provide extra
// solved paths, to measure the return from perfect estimates of how
// frequently an edge would appear in independent optimization runs.
// This program is an experimental control and must not be published.
struct TeacherLocal{
 int mode=0,count=0;
 int hist[505][505]{},mark[505][24]{};double center[505]{};
 void load(){
  mode=atoi(envs("STUDY","0"));if(!mode)return;
  auto fp=fopen(envs("SYNTHETIC_REFERENCE",""),"r");
  if(!fp)abort();
  int n,m; if(fscanf(fp,"%d%d",&n,&m)!=2||n!=N||m<24)abort();
  int start=mode&32?m-8:0,num=mode&1?1:mode&2?4:mode&4?8:mode&32?8:24;
  vector<int>q(n);
  for(int j=0;j<m;j++){
   for(int&x:q){if(fscanf(fp,"%d",&x)!=1)abort();--x;}
   if(!validOrder(q)||fullCost(q)>B)abort();
   if(j<start||j>=start+num)continue;
   for(int i=0;i<N;i++){
    int u=q[i],v=i+1<N?q[i+1]:N;
    ++hist[u][v];mark[u][count]=v;center[u]+=i;
   }
   ++count;
  }
  fclose(fp);if(count!=num)abort();
  for(int i=0;i<N;i++)center[i]/=count;
 }
 float freq(int u,int v)const{return float(mirrored?hist[v][u]:hist[u][v])/count;}
 void update(double f,const State&s){
  if(!count||!relief.strength)return;
  double t=relief.unit*(mode&8?.035:mode&16?.19:mode&64?.45:.088);
  t*=clamp(((mode&128?.65:.94)-f)*5.,0.,1.);
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   double x=freq(u,v);
   if(mode&256)x=sqrt(x);
   if(mode&512)x=x*(1.-x);
   if(mode&1024)x=-double(x==0);
   if(mode&2048)x=-min(1.,abs(center[u]-center[v]+(mirrored?-1.:1.))/50.);
   if(mode&4096)x-=.5*min(1.,abs(center[u]-center[v]+(mirrored?-1.:1.))/50.);
   if(mode&8192)x=-x;
   relief.rebate[u][v]+=float(t*x);
  }
 }
} teacherLocal;
