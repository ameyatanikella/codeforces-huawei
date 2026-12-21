"""Reference path proposals. Only positions on locally found trajectories are used."""
from release5 import *
def beacon(z,m=None):
 # bit 0..1 amount, 2,3,4 breadth and scan cutoff, 5 draw from
 # alternatives, 6..7 order guidance, 8 align, 9 slow memory,
 # 10 diversify, 11 fill faster, 12 additional old proposals in chain.
 v='static int beaconMode;'if m is None else f'static constexpr int beaconMode={m};'
 z=replace(z,'struct LinkHistory{',v+'''
static inline bool lamp(int x){return (beaconMode&x)!=0;}
struct LinkHistory{
 short loc[505][16];
 int focus=0;
 // Orient the transfer by the reference's order away from u,v.
 bool side(const State&s,int u,int i,int j,int ref,bool def)const{
  if(ref<0||!lamp(64)||abs(i-j)<3)return def;
  bool later=loc[s.p[(i+j-1)/2]][ref]>loc[u][ref];
  return i<j?later:!later;
 }
 int length(const State&s,int u,int i,int j,int ref,bool right,int gap)const{
  if(ref<0||!lamp(128))return gap;
  int limit=i<j?(right?N-j:i):i-j-1;
  int k=1,p=loc[u][ref];
  if(i<j)p=loc[s.p[(i+j-1)/2]][ref];
  while(k<min(12,limit)){
   int a=right?j+k:i-k-1;
   if((loc[s.p[a]][ref]>p)!=(right==(i>j)))break;
   ++k;
  }
  return k;
 }
''')
 if m is None:z=replace(z,' propagateWindows();',' beaconMode=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'  for(int i=0;i<N;++i)next[s.p[i]][slot]=s.at(i+1);','''  if(lamp(1024)&&count==16){
   int top=-1,r=slot;
   for(int t=0;t<16;t++){
    int shared=0;
    for(int i=0;i+1<N;i+=3)shared+=next[s.p[i]][t]==s.p[i+1];
    shared+=(t==slot)*N/18;
    if(shared>top)top=shared,r=t;
   }
   slot=r;
  }
  for(int i=0;i<N;++i)next[s.p[i]][slot]=s.at(i+1),loc[s.p[i]][slot]=i;''')
 z=replace(z,'  for(int u=0;u<N;u++)recent.next[u][t]=a[u];','  for(int u=0;u<N;u++)recent.next[u][t]=a[u],recent.loc[u][t]=N-1-recent.loc[u][t];')
 z=replace(z,'   oldP=3+(frac<.45?-1:1)*1;','''   oldP=(frac<.45?2:4)+(beaconMode&3);
   if(!(iters&4095))recent.focus=(recent.focus+1)%max(1,recent.count);''')
 z=replace(z,'chronicle.active=mobility>.26*N*N&&M<2*N;','chronicle.active=lamp(8)||(lamp(4)?mobility>.15*N*N&&M<4*N:mobility>.26*N*N&&M<2*N);')
 z=replace(z,'(chronicle.active?32767:131071)','(lamp(2048)?16383:lamp(512)?65535:chronicle.active?32767:131071)')
 z=replace(z,'  constexpr int each=2;', '  const int each=lamp(4096)?3:2;')
 z=replace(z,'  id=((r>>56)*recent.count)>>8;', '  id=lamp(256)&&(r&8)?recent.focus:((r>>56)*recent.count)>>8;')
 z=replace(z,' int gap=1+int(((r>>50&65535)*GAP)>>14);',''' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4)
  side=recent.side(s,u,x+1,y,id,side);
 int gap=1+int(((r>>50&65535)*GAP)>>14);''')
 z=replace(z,' int z=side?y+gap:x+1-gap;', ''' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4&&(r&32))
  gap=recent.length(s,u,x+1,y,id,side,gap);
 int z=side?y+gap:x+1-gap;''')
 z=replace(z,' if(int(a>>46&7)<oldP&&recent.count>=4){',' int ref=-1;\n if(int(a>>46&7)<oldP&&recent.count>=4){')
 z=replace(z,'  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  ref=lamp(256)&&(a&8)?recent.focus:(lamp(16)?(b>>56):(a>>56))*recent.count>>8;
  v=recent.next[u][ref];
  if(lamp(32)&&(v<0||s.at(i)==v)){
   ref=recent.alternative(u,ref,(b>>48)&255);v=recent.next[u][ref];
  }
  if(v<0)return false;''')
 z=replace(z,' if(side?WindowPenalty::distance(v,i-(i>j))', ' side=recent.side(s,u,i,j,ref,side);\n if(side?WindowPenalty::distance(v,i-(i>j))')
 z=replace(z,' int k=side?min(mx,j+gap):max(mn,i-gap);',''' if(ref>=0&&(a&32))gap=recent.length(s,u,i,j,ref,side,gap);
 int k=side?min(mx,j+gap):max(mn,i-gap);''')
 return z
def route(n=False):
 return rank(corrected(source(),1)if n else kagu(),128)
if __name__=='__main__':
 from cpu import cpu
 from crossing import audit
 z=beacon(route())
 c=beacon(route(True))
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 a=replace(a,' void indexRows(){',''' void indexRows(){
  for(int u=0;u<N;u++)for(int j=0;j<count;j++){
   int v=next[u][j];
   if(v<0?loc[u][j]!=N-1:loc[v][j]!=loc[u][j]+1)abort();
  }''')
 if 'build'in sys.argv:many({'cpu_beacon':cpu(z),'cpu_beaconN':cpu(c),'beaconAud':a})
 else:print(len(z),len(c))
