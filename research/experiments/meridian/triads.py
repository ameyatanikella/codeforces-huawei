from north import *
def triads(z,mode=None):
 z=replace(z,'struct Memo{',(D/'triads.inc').read_text()+'\nstruct Memo{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n triads.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'  tc=reply.entries(s,g,options,tc);','  tc=reply.entries(s,g,options,tc);\n  if(tc<=56)tc=triads.give(s,w,g,options,tc,price,depth);')
 return z.replace('limitR=.50;','limitR=.34;')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 from direct import direct
 z={'triads':triads(kagu()),'triadsD':triads(direct(kagu(),0)),'triadsN':triads(corrected(source(),1))}
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in z.items()})
 else:print({k:len(v)for k,v in z.items()})
