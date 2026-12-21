from build import *
def rally(z,mode=None):
 z=replace(z,'struct Filter{',(D/'rally.inc').read_text()+'\nstruct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n rally.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,' auto closeWindows=[&](){',' auto closeWindows=[&](){\n  rally.apply(s,win,rng,true);')
 z=replace(z,' for(;;iters++){\n  if((iters&255)==0){',''' for(;;iters++){
  if(rally.racing)rally.inspect(s,win,accepted);
  if((iters&255)==0){
   if(!(iters&16383))rally.apply(s,win,rng,true);''')
 z=replace(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft)rally.update(s,win,rng,accepted,iters,1./invT,price,pressure,frac);
   invT/=rally.heat();''')
 return z.replace('fade=.058','fade=.075').replace('limitR=.50','limitR=.34')
if __name__=='__main__':print(len(rally(kagu())))
