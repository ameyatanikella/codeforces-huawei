from north import *
from direct import direct
def agenda(z,mode=None):
 isApex='static int retried;'in z
 if isApex:z=replace(z,'static int retried;','static bool retried;')
 z=direct(z,0)
 if isApex:z=replace(z,'static bool retried;','static int retried;')
 z=replace(z,'static int directMode,directEvery;', (D/'agenda.inc').read_text()+'static int directMode,directEvery;')
 z=replace(z,'    turn(s,w,h,p);return true;', '    turn(s,w,h,p);queue0.closed(s,h,depth);return true;')
 z=replace(z,'   tide.record(s);\n  }\n  else{','   tide.record(s);queue0.spent(s,m);\n  }\n  else{')
 z=replace(z,'    reflect+=.25;adjustAt=frac;','    queue0.reset();reflect+=.25;adjustAt=frac;')
 z=replace(z,' int g=0;\n double top=-1e10;\n for(int k=0;k<(directMode&32?', ''' int g=queue0.pop(s,w,pressure);
 double top=-1e10;
 if(!g&&!(queue0.mode&64))return false;
 if(!g)for(int k=0;k<(directMode&32?''')
 z=replace(z,' directMode=0;directEvery=directMode&1?32:directMode&2?256:96;', ''' queue0.init(QMODE);queue0.reset();
 directMode=(queue0.mode&128?9:0);
 directEvery=(queue0.mode&256?32:queue0.mode&512?128:64);'''.replace('QMODE',str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))'))
 z=replace(z,'   if(soft&&frac>=(directMode&512?.13:.53)){','   queue0.on=soft&&frac>=(queue0.mode&1024?.14:.49);\n   if(queue0.on){')
 return z
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 z={'agenda':agenda(kagu()),'agendaN':agenda(corrected(source(),1))}
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{')) for k,v in z.items()})
 else:print({k:len(v)for k,v in z.items()})
