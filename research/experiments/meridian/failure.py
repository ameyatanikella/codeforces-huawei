from north import *
def failure(z,mode=None):
 z=replace(z,'struct Memo{','''struct Memo{
 int mode=0,age=0;
 double tolerance=0;
 void init(int m){
  mode=m;age=(mode&1?900:mode&2?20000:4800);tolerance=(mode&4?.01:mode&8?.06:.024);
 }
 bool blocked(const State&s,const Move&m,double budget){
  auto i=mark(s,m);
  const auto&c=saved[i>>16];
  return c.key==i&&c.when&&tide.at-c.when<age&&budget<=c.room+tolerance*scal;
 }
''')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n memo.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'tide.at-cell.when<4800&&room<=cell.room+.024*scal', 'tide.at-cell.when<memo.age&&room<=cell.room+memo.tolerance*scal')
 z=replace(z,'  return x*0x9137bc35u+', '''  if(mode&16)z^=(m.b-m.a)*253u+(m.c-m.b)*1234017u;
  if(mode&32)x^=unsigned(int(clamp(m.dC*INV_B/scal*18.,-10000.,10000.)))*2719831u;
  return x*0x9137bc35u+''')
 z=replace(z,'    // Pass the uncredited score down.', '''    // Don't spend scarce beam slots on paths that the failure
    // cache would immediately reject after the choices are fixed.
    if(!(memo.mode&64)&&memo.blocked(s,h,val))continue;
    if((memo.mode&128)&&tide.avoid(s,h,gain))continue;
    // Pass the uncredited score down.''')
 z=replace(z,'    if(tick-dead[x][y]<timeoutR)gain-=caution*scal;', '    if(tick-dead[x][y]<timeoutR&&!(memo.mode&256))gain-=caution*scal;')
 z=replace(z,'    if(gain>best){\n     if(branch)', '''    if((memo.mode&512)&&more.b&&more.a==h.a&&more.b==h.b&&more.c==h.c)continue;
    if(gain>best){
     if(branch)''')
 return z.replace('limitR=.50;','limitR=.34;')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 z={'failure':failure(kagu()),'failureN':failure(corrected(source(),1))}
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in z.items()})
 else:print({k:len(v)for k,v in z.items()})
