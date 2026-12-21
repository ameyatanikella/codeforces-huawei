"""Separate the extra penalty for early changes from the underlying
strength of the interaction costs. All modes still pay the actual bill."""
from aim import *
def toll(z):
 z=z.replace(' const double curve=0.11,', ''' int tollMode=atoi(envs("MODE","0"));
 double sur=0;
 const double curve=0.11,''')
 z=z.replace(' double pressure=0.0,price=1.0;',''' double pressure=0.0,price=1.0;
 double steep=tollMode&1?.12:tollMode&2?.24:tollMode&4?.49:tollMode&8?.72:.34;
 if(tollMode&16)steep=0;
 if(tollMode&32)steep=-.13;
 if(tollMode&64)steep=-.27;
 if(tollMode&128)steep*=extra;
 if(tollMode&256)steep=min(.30,steep);
 if(tollMode&512)steep*=sqrt(extra);
 if(tollMode&1024)steep*=min(1.,1./(extra+.15));
 if(tollMode&2048)steep=steep/max(.65,extra);
 if(tollMode&4096)steep=initprice*extra;''')
 z=z.replace('    if(mainPass)price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','''    if(mainPass){
     double end=tollMode&8192?.32:tollMode&16384?.54:tollMode&32768?.945:pEnd;
     double v=clamp(1.-frac/end,0.,1.);
     if(tollMode&65536)v=clamp((end-frac)*6.,0.,1.);
     if(tollMode&131072)v*=v;
     if(tollMode&262144)v*=1.8*v-.8;
     if(tollMode&524288)v*=clamp((frac-.06)*7.,0.,1.);
     if(tollMode&1048576)v=1.-abs(2.*v-1.);
     if(tollMode&2097152)v=clamp(1.-frac/.3,0.,1.)-clamp((.7-frac)/.6,.0,.47);
     if(tollMode&4194304)v=clamp(1.-frac/.4,0.,1.)*.7+v*.3;
     price=1.0+steep*v;sur+=price-1.;
    }''')
 z=z.replace('purse.reset();closeWindows();', 'fprintf(stderr,"toll %ld %ld %.5f %.5f %.5f %.5f\\n",iters,accepted,extra,steep,sur*256/max(1L,iters),s.cost*INV_B);purse.reset();closeWindows();')
 assert 'price=1.0+steep*v' in z and 'toll %ld' in z
 return z
if __name__=='__main__':(b/'tollgate.cpp').write_text(toll(direct(linnet(),5)))
