"""Temporary scalarizations of quality, risk and price during the walk.
Keep the exact official log objective in the state, elite set and best test."""
from beacon import route
from build import *
from crossing import audit
from cpu import cpu
import re
def tilt(z,m=None):
 # Only the walk and its proposal mechanics change. The final prefix search,
 # feasible answer comparisons and global score functions stay unaltered.
 start=z.index('static void edgePrices(')
 end=z.index('// A beam over arbitrary ordered prefixes',start)
 pre,w,post=z[:start],z[start:end],z[end:]
 decl='static int tiltMode;' if m is None else f'static constexpr int tiltMode={m};'
 pre+=decl+'''
static double tariff=.002,tinyFee=2e-6;
'''
 w,count=re.subn(r'(?<![.0-9])(?:2\.?e-6|\.000002)(?!\d)','tinyFee',w)
 assert count>=11,count
 w,count=re.subn(r'(?<![.0-9])0?\.002(?=\*)','tariff',w)
 assert count>=7,count
 w=replace(w,'   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   double skew=0;
   if(mainPass&&shortlist&&frac<.92){
    double u=clamp((.92-frac)*3.0,0.,1.);
    double phase=6.283185307179586*frac*(tiltMode&8?1.25:tiltMode&16?8.5:3.25);
    double wiggle=cos(phase);
    if(tiltMode&32)wiggle=1.;
    if(tiltMode&64)wiggle=-wiggle;
    if(tiltMode&128)u*=clamp((frac-.24)*3.5,0.,1.);
    if(tiltMode&256)u*=clamp((.68-frac)*4.,0.,1.);
    double zeta=(tiltMode&4?.21:tiltMode&512?.045:.105)*u;
    double change=(tiltMode&1)?wiggle*zeta:0.;
    tariff=.002*(1.+change);tinyFee=.001*tariff;
    if(tiltMode&2)skew=zeta*(tiltMode&1024?-wiggle:tiltMode&2048?sin(phase):wiggle);
   }else tariff=.002,tinyFee=2e-6;''')
 w=replace(w,'if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);', 'if(mainPass)price=(1.0+skew)*(1.0+initprice*extra*max(0.0,1.0-frac/pEnd));')
 w=replace(w,'purse.reset();closeWindows();','tariff=.002;tinyFee=2e-6;purse.reset();closeWindows();')
 z=pre+w+post
 if m is None:z=replace(z,' propagateWindows();',' tiltMode=atoi(envs("TRIAL","0"));propagateWindows();')
 assert 'logq(G)-(double)cost*INV_B-0.002*E;' in z
 return z
if __name__=='__main__':
 a=tilt(route())
 b=tilt(kagu().replace('limitR=.50;','limitR=.34;'))
 c=audit(replace(a,'struct Filter{','static int debt=0;\nstruct Filter{'))
 print(len(a),len(b))
 if 'build'in sys.argv:many({'cpu_tilt':cpu(a),'cpu_arc':cpu(b),'tiltAud':c})
