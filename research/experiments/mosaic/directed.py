exec((d/'chronos.py').read_text())
s=s.replace('envs("DEGREE","7")','envs("DEGREE","16")').replace('envs("PRICE",".24")','envs("PRICE",".9")').replace('envs("STEPS","10")','envs("STEPS","14")')
s=s.replace(' float belief[505]', ''' float boost=atof(envs("POWER","3.5")),bias=atof(envs("DIR","1.0")),limit=atof(envs("COST",".30"));
 float peak[505][505];
 float penalty(const Edge&g,int k){
  int x=clamp(k,g.l,g.h);
  auto v=p[g.base+x-g.l];
  return min(limit,peak[g.u][g.v]-v.x-v.y+.05f*abs(k-x));
 }
 double adjust(int u,int v,int i,int j,int &code,double offset){
  int n=ids[u][v];
  if(!n)return -.7*boost*limit;
  auto &g=e[n];
  double keep=penalty(g,i-(i>j));
  double pull=penalty(g,j-(i<j));
  if(bias)code=(((offset+bias*(pull-keep)>=0)?2:1)<<16)|v;
  return -boost*min(keep,pull);
 }
 float belief[505]''')
s=s.replace('   hint[g.u][g.v]=f*clamp','   peak[g.u][g.v]=best;hint[g.u][g.v]=f*clamp')
s=s.replace('+timetable.hint[u][v];','+timetable.hint[u][v]+timetable.adjust(u,v,i,j,entry,(penU-penV)*r);')
s=s.replace('struct TimedGraph{','struct TimedGraph{\n struct Edge;')
