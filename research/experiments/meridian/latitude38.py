"""Archive overlap and acceptance feedback across two fast engines and the original."""
from harbor import r4
from release10 import fix,issue10
from beacon import route
from build import *
def latitude(z,m=None):
 decl='static int latitude;'if m is None else f'static constexpr int latitude={m};'
 z=replace(z,'struct LinkHistory{',decl+'''
static double signedOverlap;
struct LinkHistory{''')
 if m is None:z=replace(z,' propagateWindows();',' latitude=atoi(envs("TRIAL","0"));propagateWindows();')
 z=replace(z,'chronicle.active=mobility>.26*N*N&&M<2*N;','chronicle.active=latitude&1?mobility>.15*N*N&&M<4*N:mobility>.26*N*N&&M<2*N;')
 z=replace(z,'   oldP=3+(frac<.45?-1:1)*1;', '''   if(!(iters&8191)&&recent.count>=8){
    int same=0;
    for(int i=0;i+1<N;i++)same+=trust[s.p[i]];
    double avg=double(same)/(recent.count*(N-1));
    double excess=clamp((avg-(.50+.30*frac))*5.,-1.,1.);
    signedOverlap+=.20*(excess-signedOverlap);
   }
   oldP=(frac<.45?2:4)+!!(latitude&2);
   if(latitude&32)oldP=clamp(oldP+(signedOverlap<-.38)-(signedOverlap>.38),1,6);''')
 z=replace(z,' rare=13;activeP=4;', ' signedOverlap=0;rare=13;activeP=4;')
 z=replace(z,'    double decay=shortlist&&mainPass?fade:0.01;', '''    double decay=shortlist&&mainPass?(latitude&4?.096:fade):0.01;
    if((latitude&32)&&shortlist&&mainPass)decay*=exp(.40*signedOverlap);''')
 z=replace(z,'int x=N-1-max(1,N/32);', '''int divisor=(latitude&8)?18:32;
  if(latitude&128)divisor=clamp(int(divisor*(1.-.51*signedOverlap)),10,56);
  int x=N-1-max(1,N/divisor);''')
 z=replace(z,'    reflect+=.25;', '    reflect+=latitude&16?.17:.25;')
 z=replace(z,'double reflect=.385;'if 'double reflect=.385;' in z else 'double reflect=E_REF==1?2.0:.385;', 'double reflect=latitude&16?.247:.385;')
 z=replace(z,'  v=recent.next[u][(a>>56)*recent.count>>8];if(v<0)return false;', '''  int ref=(a>>56)*recent.count>>8;
  v=recent.next[u][ref];
  if((latitude&64)&&(v<0||s.at(i)==v)){
   ref=recent.alternative(u,ref,(b>>48)&255);v=recent.next[u][ref];
  }
  if(v<0)return false;''')
 z=replace(z,'  constexpr int each=2;','  const int each=(latitude&256)?3:2;')
 z=replace(z,'(chronicle.active?32767:131071)','(chronicle.active?((latitude&512)&&signedOverlap>.2?65535:32767):131071)')
 return z
if __name__=='__main__':
 from cpu import cpu
 from crossing import audit
 a,b,c=latitude(r4()),latitude(fix(5)),latitude(route())
 ab=audit(replace(a,'struct Filter{','static int debt=0;\nstruct Filter{'))
 bb=audit(replace(b,'struct Filter{','static int debt=0;\nstruct Filter{'))
 print([len(x) for x in [a,b,c]])
 if 'build'in sys.argv:many({'cpu_lat':cpu(a),'cpu_lat7':cpu(b),'cpu_latK':cpu(c),'latAud':ab,'lat7Aud':bb})
