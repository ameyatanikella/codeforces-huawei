from north import *
def race(z,mode=None):
 z=replace(z,'struct Filter{',(D/'race.inc').read_text()+'\nstruct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n relay0.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,' WindowPenalty win;\n State peak;',' WindowPenalty win{};\n State peak;')
 s='relay0.tick(s,win,hist,adj,ema,control,fraction,iters,price,pressure,1./invT,'
 z=replace(z,' auto closeWindows=[&](){',' auto closeWindows=[&](){\n  if(relay0.live)'+s+'true);')
 z=replace(z,'    reflect+=.25;adjustAt=frac;', '    if(relay0.live)'+s+'true);\n    reflect+=.25;adjustAt=frac;')
 z=replace(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','   if(soft)'+s+'false);\n   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));')
 return z.replace('limitR=.50;','limitR=.34;')
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 p={'race':race(kagu()),'raceN':race(corrected(source(),1))}
 if len(sys.argv)==1:print({k:len(v)for k,v in p.items()})
 else:
  cpumany(p)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in p.items()})
