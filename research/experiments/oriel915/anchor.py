"""When a new connection is chosen from a historical route, select the
third cut using that same route. No edge is permanently fixed."""
from surge import *
def anchor(z=None):
 z=z or surge()
 i=z.index('static inline __attribute__((always_inline)) bool fan(')
 j=z.index('// For an attempted exchange',i)
 f=z[i:j]
 z=z[:i]+z[j:]
 f=one(f,'  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  ref=(a>>56)*recent.count>>8;
  v=recent.next[u][ref];
  if((linkMode&1)&&(v<0||s.at(i)==v)){
   ref=recent.alternative(u,ref,(a>>5)&255);
   v=recent.next[u][ref];
  }
  if(v<0)return false;''')
 f=one(f,' int i=s.pos[u]+1,e=tableQ',' int ref=-1;int i=s.pos[u]+1,e=tableQ')
 f=one(f,' if(mn>mx)return false;', ''' if(mn>mx)return false;
 if(ref>=0&&(linkMode&2)){
  gap=1;
  if(side){
   while(gap<16&&j+gap<N&&recent.next[s.p[j+gap-1]][ref]==s.p[j+gap])++gap;
  }else{
   while(gap<16&&i-gap>0&&recent.next[s.p[i-gap-1]][ref]==s.p[i-gap])++gap;
  }
 }''')
 f=one(f,' uint32_t l=junction[u][v]', ''' if(ref>=0&&(linkMode&12)){
  bool rev=(a>>39)&1;
  for(int r=0;r<2;r++){
   int w=-1;
   if((rev^r)&&y<N&&(linkMode&4)){
    int t=recent.next[y][ref];
    w=t<0?N:s.pos[t];
   }else if(!(rev^r)&&x<N&&(linkMode&8)){
    int t=chronicle.parent[x][ref];
    w=t<0?0:s.pos[t]+1;
   }
   if(w>=mn&&w<=mx){
    k=w;break;
   }
  }
 }
 uint32_t l=junction[u][v]''')
 f=one(f,'  int w=k+(side?t:-t);', '''  int w=k+(side?t:-t);
  if((linkMode&16)&&t>0)w=k+((side^(t%2==1))?1:-1)*((t+1)>>1);''')
 f=one(f,'  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;', '''  if(linkMode&32){
   int L=min({i,j,w}),R=max({i,j,w}),M=i+j+w-L-R;
   if((L+R-M>hi[s.p[L]]+8)|(L<lo[s.p[M]]-8))continue;
   if((R-1>hi[s.p[M-1]]+8)|(L+R-M-1<lo[s.p[R-1]]-8))continue;
  }
  int o=w?s.p[w-1]:N,d=w<N?s.p[w]:N;''')
 z=one(z,'static void anneal(', 'static int linkMode;\n'+f+'static void anneal(')
 z=one(z,' multiK=4;nShift=GAP;', ''' linkMode=atoi(envs("MODE","0"));multiK=clamp(atoi(envs("WAYS","4")),1,5);nShift=GAP;''')
 z=one(z,'   oldP=3+(frac<.45?-1:1)*1;', '''   oldP=3+(frac<.45?-1:1)*1;
   if(linkMode&64)oldP=frac<.32?2:frac<.69?4:6;
   if(linkMode&128)chance=15;''')
 return z
if __name__=='__main__':build('anchor',trial(anchor()))
