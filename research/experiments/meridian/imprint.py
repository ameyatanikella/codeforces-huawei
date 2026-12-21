from north import *
def guide(z,mode=None):
 a=(D/'imprint.inc').read_text().replace('//FASTSYNC','FV[x][y]+=d;'if 'FV_invQG' in z else '')
 z=replace(z,'struct Filter{',a+'struct Filter{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n guide.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'    adjustAt=frac+.052;', '    guide.active=false;\n    adjustAt=frac+.052;')
 z=replace(z,'   if(soft&&frac>=archStart', '   if(soft)guide.select(s,frac,iters,pressure);\n   if(soft&&frac>=archStart')
 z=replace(z,'    if(frac>=.12&&frac<.959)relief.update(s,frac);','    if(frac>=.12&&frac<.959)relief.update(s,frac);')
 return z.replace('limitR=.50;','limitR=.34;')
def program():
 return {'imprint':guide(kagu()),'imprintN':guide(corrected(source(),1))}
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 p=program()
 if len(sys.argv)==1:print([len(v)for v in p.values()])
 else:
  cpumany(p)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in p.items()})
