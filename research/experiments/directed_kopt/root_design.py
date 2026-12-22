"""Compare outgoing/incoming archive proposals and the mix of root generators.

Both ends of the archive are indexed by solution, allowing a cut to copy
a coherent prefix on either side in constant time for the root lookup.
"""
from firstdesign import base65,policy
from design_tools import *
n='lkroots'
axes=['history_start','history_end','incoming','fan_retry','fan_match','skip_match',
      'fan_early','fan_late','coalition','more_active','pool_age','early_filter',
      'extension','chain_width','nearby','dynamic_price']
study=Study(n,axes)
def build(parent=None,bits=None):
 z=parent or policy(base65(),changes=1.78,cooling=.09,price=.59,depth=10,gate=.8,relief=.79,reflect=.445)
 if bits is None:z=options(z)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub(' int next[505][16];',' int next[505][16],before[505][16];')
 sub(' void indexRows(){',''' void indexRows(){
  for(int i=0;i<N;i++)fill_n(before[i],16,-1);
  for(int i=0;i<N;i++)for(int j=0;j<count;j++){
   int v=next[i][j];if(v>=0)before[v][j]=i;
  }''')
 sub('  v=recent.next[u][id];\n  if(v<0||s.at(x+1)==v){','''  if(on(2)&&(r&16)&&x+1<N){
   int before=recent.before[s.p[x+1]][id];
   if(before>=0&&before!=u){u=before;x=s.pos[u];}
  }
  v=recent.next[u][id];
  if(v<0||s.at(x+1)==v){''')
 sub(' if(!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){',' if(!on(5)&&!(e>>16)&&oldP>int(r>>47&7)&&recent.count>=4){')
 sub(' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535;',' int i=s.pos[u]+1,e=tableQ[u][a>>35&31],v=e&65535,tour=-1;')
 sub('  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  tour=(a>>56)*recent.count>>8;
  if(on(2)&&(a&16)&&i<N){
   int before=recent.before[s.p[i]][tour];
   if(before>=0&&before!=u){u=before;i=s.pos[u]+1;}
  }
  v=recent.next[u][tour];
  if(on(3)&&(v<0||s.at(i)==v)){
   tour=recent.alternative(u,tour,(a>>6)&255);
   v=recent.next[u][tour];
  }
  if(v<0)return false;''')
 sub(' int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;', ''' if(on(4)&&tour>=0){
  gap=1;
  if(side){while(j+gap<N&&recent.next[s.p[j+gap-1]][tour]==s.p[j+gap])++gap;}
  else{while(i>gap&&recent.next[s.p[i-1-gap]][tour]==s.p[i-gap])++gap;}
 }
 int mn=i<j?(side?j+1:0):j+1,mx=i<j?(side?N:i-1):i-1;''')
 sub('   oldP=3+(frac<.45?-1:1)*1;', '   oldP=frac<.44?(on(0)?4:1):(on(1)?6:3);')
 sub('   chance=frac<.42?10:11;', '   chance=frac<.42?(on(6)?12:6):(on(7)?13:7);')
 sub(' rare=13;activeP=4;oldP=2;GAP=6;coalP=6;', ' rare=13;activeP=on(9)?7:2;oldP=2;GAP=6;coalP=on(8)?8:4;')
 sub('chronicle.active?32767:131071','on(10)?(chronicle.active?65535:262143):(chronicle.active?16383:65535)')
 sub('(.45+frac)','(on(11)?1.24-.6*frac:.45+frac)')
 sub('layers=12;recovery=1.63;', 'layers=12;recovery=on(12)?2.41:1.31;')
 sub('nextK=30;stepK=5;', 'nextK=on(13)?42:24;stepK=on(13)?7:4;')
 sub('const unsigned shortlist=N<50?0u:(4*arcs<N?6:13);', 'const unsigned shortlist=N<50?0u:(on(14)?(4*arcs<N?4:8):(4*arcs<N?9:17));')
 sub('if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);', 'if(mainPass)price=1.0+(on(15)?clamp((s.cost*INV_B-.4)*1.98,.12,.94):initprice)*extra*max(0.0,1.0-frac/pEnd);')
 if bits is not None:
  for i in range(16):
   assert f'on({i})'in z,i
   z=z.replace(f'on({i})','true'if (bits>>i&1)else'false')
  assert 'STUDY'not in z
 return z
if __name__=='__main__':
 if len(sys.argv)>1:study.report(sys.argv[1:])
 else:
  write(n,build());cc(n)
  study.run('lkroots_a','balance66',5890593,(47,65,85,88,90,91,92))
  from sequential import run
  run('afterroots')
