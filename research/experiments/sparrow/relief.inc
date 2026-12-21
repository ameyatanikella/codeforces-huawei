// A poor transition can move through the route as an unresolved link.
// A smooth cap on its loss applies only to the walk. The stored incumbent
// and all costs, gains, risks and feasibility checks use the original data.
struct Relief{
 int mode=0;
 double strength=0,hurdle=0,slope,unit,limit,base=0;
 float rebate[505][505];
 void init(){
  mode=atoi(envs("MODE","0"));
  strength=0;
 }
 void update(const State&s,double frac){
  slope=.001*s.invQG;unit=.001+38*min(.01,s.invQG);
  double loss[505];
  auto risk=[&](int u,int v){
   unsigned e=junction[u][v];
   return res[u]+bid[v]-(e&524287)*slope+(e>>19)*.000002;
  };
  for(int k=0;k<N-1;k++)loss[k]=risk(s.p[k],s.p[k+1]);
  int x=N-1-max(1,N/(mode&1?12:mode&2?96:32));
  nth_element(loss,loss+x,loss+N-1);
  double h=loss[x]+(mode&4?-.05:mode&8?.11:.035)*unit;
  if(!base||mode&128)base=h;
  else base+=.22*(h-base);
  hurdle=max(.03*unit,base);
  strength=mode&16?.42:mode&32?.97:.76;
  strength*=clamp(((mode&512)?.8:.958)-frac,0.,.16)*6.25;
  if(mode&1024)strength=-.36;
  limit=(mode&64?.25:.70)*unit;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++)
   rebate[u][v]=float(strength*clamp(risk(u,v)-hurdle,0.,limit));
 }
 inline double local(int x,int y,int z,int A,int B,int C)const{
  return rebate[x][B]+rebate[y][C]+rebate[z][A]-rebate[x][A]-rebate[y][B]-rebate[z][C];
 }
 inline double add(const State&s,const Move&m)const{
  if(!strength||m.type)return 0.;
  int a=m.a,b=m.b,c=m.c;
  return local(a?s.p[a-1]:N,s.p[b-1],s.p[c],s.p[a],s.p[b],c+1<N?s.p[c+1]:N);
 }
} relief;
