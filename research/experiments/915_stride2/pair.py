from pathlib import Path
import sys
d=Path(__file__).parent
s=(d.parent/'915_chain_throughput/reuse.cpp').read_text()
def pairs(count,prior=False):
 code='''  // Match the two loose ends simultaneously. Only a cyclic
  // ordering of the three cuts reconnects the directed path.
  for(int a=0;a<min(limit,COUNT);a++){
   int j=s.pos[PREF[u*24+a]&65535];
   if(j==g||j+1==g)continue;
   for(int b=0;b<min(n,COUNT-a);b++){
    int k=s.pos[invQ[v][b]]+1;
    if(g<j?(k<g||k>j):(k>j&&k<g))options[tc++]={g,j,k};
   }
  }
'''.replace('COUNT',str(count))
 at='  tc=reply.entries(s,g,options,tc);'
 return s.replace(at,at+'\n'+code if prior else code+at)
def link(s):
 # Reattach the other endpoint using a previous strong link of the agent displaced by this join.
 return s.replace('   int gap=len;', '''   int gap=len;''').replace('   for(int side=0;side<(t<0?1:2);side++){','''   // A previous successor of xj gives a candidate for yk.
   // A predecessor of yi gives a candidate for xk.
   if(t>=20&&xj<N&&yi<N){
    int l=PREFN[xj]?s.pos[PREF[xj*24]&65535]:a;
    int r=nr[yi]?s.pos[invQ[yi][0]]+1:b;
    if(i>j?(l>a&&l<b):(l<a||l>b))k0=l;
    if(i>j?(r>a&&r<b):(r<a||r>b))k1=r;
   }
   for(int side=0;side<(t<0?1:2);side++){''')
def archive(s):
 return s.replace('  constexpr int each=2;', '  constexpr int each=3;').replace('   if((p||q)&&a!=-1', '''   if(p)for(int c=0;c<r;c++)send(g,s.pos[out[c]],i);
   if(q)for(int c=0;c<l;c++)send(g,j,s.pos[old[c]]+1);
   if((p||q)&&a!=-1''').replace('tc=reply.entries(s,g,options,tc);', 'tc=reply.entries(s,g,options,tc);if(tc>=8)trials=min(20,trials);')
v={'twins':pairs(3),'lead':pairs(2,True),'link':link(s),'weave':archive(s)}
from build import build
build(v,sys.argv[1:])
