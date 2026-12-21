from build import *
# An ordered reference may be read in either direction. Its inverse
# array is rebuilt at the same time as its forward edges.
def twin(s):
 s=replace(s,' int next[505][16];',' int next[505][16],back[505][16];')
 s=replace(s,'  for(int i=0;i<N;++i)next[s.p[i]][slot]=s.at(i+1);','  for(int i=0;i<N;++i){next[s.p[i]][slot]=s.at(i+1);back[s.p[i]][slot]=s.at(i-1);}')
 a=s.index(' for(int t=0;t<recent.count;t++){',s.index('static void mirror('))
 b=s.index(' auto flip=',a)
 return s[:a]+' swap(recent.next,recent.back);\n'+s[b:]
def fan(s):
 s=replace(s,' int j=s.pos[v];if(i==j||i-1==j)return false;',' int j=s.pos[v];if(i==j||i-1==j)return false;')
 s=replace(s,' int kept=-1;\n for(int t=0;t<multiK;t++){',''' int kept=-1;
 // The reference links u to v. Follow the alternating exchange
 // through v's old predecessor or the old successor of u.
 int match=-1;
 if(!(e>>16)&&recent.count>=4&&int(a>>46&7)<oldP){
  int ref=(a>>56)*recent.count>>8;
  int d=y==N?-1:recent.next[y][ref],o=x==N?-1:recent.back[x][ref];
  int s0=d>=0?s.pos[d]:N,s1=o>=0?s.pos[o]+1:0;
  auto ok=[&](int z){return z!=i&&z!=j&&((z>min(i,j)&&z<max(i,j))==(i>j));};
  if(ok(s0))match=s0;
  if(ok(s1)&&(match<0||!side))match=s1;
 }
 for(int t=0;t<multiK;t++){''')
 s=replace(s,'  if(w<mn||w>mx)break;','  if(t==0&&match>=0)w=match;else if(w<mn||w>mx)break;')
 return s
def chunk(s):
 s=replace(s,' int z=side?y+gap:x+1-gap;',''' // Retain as much of the agreeing path as the move can carry.
 if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){
  int ref=(r>>56)*recent.count>>8;
  gap=1;
  if(side){while(y+gap<N&&recent.next[s.p[y+gap-1]][ref]==s.p[y+gap])++gap;}
  else{while(x>=gap&&recent.next[s.p[x-gap]][ref]==s.p[x+1-gap])++gap;}
 }
 int z=side?y+gap:x+1-gap;''')
 return s
save('mooring',fan(twin(base)))
save('hawser',chunk(base))
