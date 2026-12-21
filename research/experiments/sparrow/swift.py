from purse import *
from tide import tide
from coil import coil
def swift(z):
 z=purse(z)
 first=z.index('struct Purse{')
 z=z[:first]+z[first:z.index(' void clear(const State&s,double price){',first)].replace(' int mode;','').replace('mode&4?.15:mode&8?.012:.05','.05').replace('mode&2?.92:mode&16?.25:.60','.92').replace('mode&32?.0:.1','.1').replace('if(mode&64)r=.5+clamp((bas[u]-bb[v])/scal,-.35,.35);','').replace('(mode&128)?.09*scal:0','0')+z[z.index('} purse;',first):]
 z=z.replace('purse.mode=atoi(envs("MODE","1"));','').replace('(purse.mode&1)&&','').replace('if((purse.mode&256)&&!(iters&65535))purse.clear(s,price);','')
 z=tide(z)
 z=z[:z.index('struct Tide {')]+'''struct Tide {
 int at=2048,full[32768];
 '''+z[z.index(' int index(ll c,ll g,ll e)const{'):z.index(' void start(int m){')]+'''
 bool avoid(const State&s,const Move&m,double gain)const{
  return at-full[index(s.cost+m.dC,s.Gi+m.dGi,s.Ei+m.dEi)]<=32;
 }
 '''+z[z.index(' void record(const State&s){'):]
 z=re.sub(r'(Tide::Cut \w+\(s,\w+\);|tide\.commit\(s,\w+\);|int Tide::Cut::tideMode.*|tide.start.*|if\(!\(iters&255\)\)tide.prepare.*)','',z)
 return z
def ribbon():
 z=coil(tide(purse(rook())))
 z=z.replace('coil.mode=atoi(envs("MODE","3"));','coil.mode=atoi(envs("MODE","3"))>>16;').replace('tide.start(atoi(envs("MODE","3")));','tide.start(atoi(envs("MODE","3"))>>4&2047);').replace('purse.mode=atoi(envs("MODE","1"));','purse.mode=atoi(envs("MODE","1"))&15;')
 return z
if __name__=='__main__':
 (b/'ribbon.cpp').write_text(ribbon())
 ship('swift',swift(rook()),300)
