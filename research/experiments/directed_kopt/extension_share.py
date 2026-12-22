"""Trade another improving continuation for a fresh search elsewhere.

The extension is free of additional temperature credit. A failed extension
always falls back to the already paid transition. The ordinary search RNG
is independent of the bounded random sample at that decision.
"""
from firstdesign import *
def add(z,mode):
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 code='''struct ExtensionShare{
 double size=0,pace=.5,conversion=.36;
 int active=0;
 RNG random{0x6389101249112ULL};
 void prepare(){size=N/500.;size*=size*size;}
 bool take(double bonus,double gain){
  double base=1.-.89*size;
  double p=BASEPROB;
  return random.uni()<clamp(p,.025,1.);
 }
 void see(bool yes){conversion+=.009*(yes-conversion);}
 void batch(double f,long it){
  double k=it/max(.05,f)/max(50,N);
  pace=clamp((k-15000.)/32000.,0.,1.);
 }
} extensionShare;
'''
 variant=['base','base+.31*clamp(bonus/scal,-.5,.55)+.82*(conversion-.32)','(.12+.91*pace)+.55*clamp((bonus-gain*.4)/scal,-.5,.65)+.8*(conversion-.35)'][mode]
 code=code.replace('BASEPROB',variant)
 if mode==0:
  code=code.replace('double size=0,pace=.5,conversion=.36;', 'double size=0;')
  code=cut(code,' void see(bool yes)','} extensionShare;')
 if mode!=2 and mode!=0:code=cut(code,' void batch(double f,long it)','} extensionShare;')
 sub('static int extraSteps;',code+'static int extraSteps;')
 sub('    if(depth&&extraSteps){','    if(depth&&extraSteps&&extensionShare.take(bonus,gain)){')
 if mode:
  sub('     if(chainStep(s,w,h,p*pressure,price,pressure,depth-1)){', '''     bool added=chainStep(s,w,h,p*pressure,price,pressure,depth-1);
     extensionShare.see(added);
     if(added){''')
 if mode==2:
  sub('   if(adapt&&iters&&(iters&8191)==0){','   if(adapt&&iters&&(iters&8191)==0){\n    extensionShare.batch(frac,iters);')
 sub(' scan=2;term=.6;', ' extensionShare.prepare();scan=2;term=.6;')
 return z
def choices():
 versions={90:base65(),91:(root/'research/sources/former_names/solver_pathlk78.cpp').read_text(),92:moves()}
 out={}
 for i,(k0,z) in enumerate(versions.items()):
  z=policy(z,changes=1.8,cooling=[.089,.091,.104][i],relief=.795,price=.64,depth=[10,9,10][i],gate=[.76,.72,.77][i],reflect=.46)
  z=add(z,i)
  if i==0:z=z.replace('strength=0.795;','strength=.73+.21*extensionShare.size;').replace('strength=.73+.21*extensionShare.size;','strength=.73+.21*(N/500.)*(N/500.)*(N/500.);')
  out[k0]=compact(z)
 return out
if __name__=='__main__':
 packgroup(choices(),'extend15')
