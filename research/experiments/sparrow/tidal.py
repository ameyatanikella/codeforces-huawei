"""Draw incoming offers at the cut of the originally requested agent.
When the sampled path is already present, seek a different predecessor.
Evaluate using the unmodified move, chain, cost and feasibility checks."""
from kagu import *
def change(z,fixed=None):
 live=fixed is None
 def sub(a,h,n=1):
  nonlocal z
  assert z.count(a)==n,(a,z.count(a));z=z.replace(a,h)
 h='static int invK,invQ[505][12],nr[505];'
 sub(h,'')
 core="""
// A displacement keeps the right endpoint of the sampled cut.
struct Tidal{
 int mode=0;
 TEST
 bool draw(const State&s,int&u,int&v,int&e,uint64_t code,int target,int kind){
  if(!(mode&kind))return false;
  int at=s.pos[u]+1;
  bool idle=at<N&&v==s.p[at];
  unsigned key=(uint32_t(code)+uint32_t(code>>32))*0x9e3779b9u;
  int q=mode&4?4:mode&8?1:0;
  if(!idle&&(int(key>>29)>=q))return false;
  if((mode&16)&&!target)return false;
  if((mode&32)&&target)return false;
  if((mode&64)&&idle&&(key&1))return false;
  int b=mode&128?u:at<N?s.p[at]:-1;
  if(b<0||!nr[b])return false;
  int n=min(nr[b],(mode&256)?4:10);
  unsigned h=(key>>4)&31;
  int i=slotsQ[n][h],a=invQ[b][i];
  int p=s.at(s.pos[b]-1);
  if(a==p){if(n==1)return false;i=(i+1+((key>>10)&7)%(n-1))%n;a=invQ[b][i];}
  if(a==b||a==p)return false;
  SCORE
  u=a;v=b;e=v;
  if(mode&512){
   int l=s.pos[u],r=s.pos[v];
   int x=WindowPenalty::distance(v,l+(l<r)),y=WindowPenalty::distance(u,r-(l<r));
   if(x!=y)e|=(x<y?2:1)<<16;
  }
  return true;
 }
} tidal;
"""
 if live:
  core=core.replace('TEST','long changed=0,failed=0,old=0,bent=0,checks=0,accept=0,repair=0,wins=0;bool seen=false;').replace('SCORE','''changed++;failed+=idle;old+=target;bent+=kind==2;seen=true;
  if((mode&8192)&&!(changed&31)){if(!canBeAdj(a,b)||s.at(s.pos[a]+1)==b)abort();checks++;}''')
  sub(' propagateWindows();',' propagateWindows();tidal.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''fprintf(stderr,"tidal %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld\\n",iters,accepted,tidal.changed,tidal.failed,tidal.old,tidal.bent,tidal.checks,tidal.accept,tidal.repair,tidal.wins);purse.reset();closeWindows();''')
  sub('  Move m;\n  double carry=-1;', '  tidal.seen=false;Move m;\n  double carry=-1;')
  sub('     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){','''     if(tidal.seen)++tidal.repair;
     if(chainStep(s,win,m,d+coin,price,pressure,prevDepth)){
      if(tidal.seen)++tidal.wins;''')
  sub('if(!m.type){turn(s,win,m,diff);}', 'if(!m.type){turn(s,win,m,diff);if(tidal.seen)++tidal.accept;}')
 else:
  core=core.replace('TEST','').replace('SCORE','').replace('int mode=0;',f'static constexpr int mode={fixed};')
  assert fixed&3
 sub('static int oldP=',h+core+'static int oldP=')
 if live or fixed&1:
  # Do not use an obsolete historical continuation for a displaced request.
  sub(' int y=s.pos[v];\n if(y==x||y==x+1)return false;', ''' bool alt=tidal.draw(s,u,v,e,r,oldP>int(r>>47&7)&&recent.count>=4,1);
 if(alt)x=s.pos[u];
 int y=s.pos[v];
 if(y==x||y==x+1)return false;''')
  sub(' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){',' if(!alt&&!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){')
 if live or fixed&2:
  sub(' int j=s.pos[v];if(i==j||i-1==j)return false;', ''' if(tidal.draw(s,u,v,e,a,oldP>int(a>>46&7)&&recent.count>=4,2))i=s.pos[u]+1;
 int j=s.pos[v];if(i==j||i-1==j)return false;''')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for mode in [None,1,2,3,11,531]:
  z=change(kagu(),mode);print('mode',mode,len(z))
  if mode is None and 'inspect'not in os.environ:
   p=b/'tidal.cpp'
   if p.exists():assert p.read_text()==z
   else:p.open('x').write(z)
