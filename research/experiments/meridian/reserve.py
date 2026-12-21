from north import *
def reserve(z,mode=None):
 a=(D/'reserve.inc').read_text()
 z=replace(z,'struct Relief{',a+'\nstruct Relief{')
 z=replace(z,' if(shortlist)initQ(shortlist);',' if(shortlist)initQ(shortlist);\n reserve0.init('+(str(mode)if mode is not None else 'atoi(envs("TRIAL","0"))')+');')
 z=replace(z,'  slope=.001*s.invQG;unit=.001+38*min(.01,s.invQG);','''  slope=.001*s.invQG;unit=.001+38*min(.01,s.invQG);
  reserve0.refresh(frac,unit);''')
 z=replace(z,'  strength=.855;','  strength=reserve0.cfg&4096?.745:reserve0.cfg&8192?.943:.855;')
 price='''strength*clamp(risk(u,v)-hurdle+unit*(reserve0.alpha*reserve0.signal(u,v)-reserve0.tilt),0.,limit)'''
 z=replace(z,'strength*clamp(risk(u,v)-hurdle,0.,limit)',price)
 z=replace(z,'  double ceiling=depth?pruneR*scal:0.;','''  double ceiling=depth?pruneR*scal:0.;
  double paid=relief.strength?relief.rebate[u][v]:0.;
  auto attempt=[&](bool success,bool kept){
   if(depth>0)reserve0.sample(u,v,-low,-low-paid,room,success,kept);
  };''')
 z=replace(z,'    reply.write(reply.record(s,h,g));','    attempt(true,true);reply.write(reply.record(s,h,g));')
 z=replace(z,'    gain+=min(ceiling,weightR*opt);','''    double earned=weightR*opt;
    if(reserve0.correction>0){
     int a=xi,b=yj;
     if(weak(xi,yj)<opt)a=xj,b=yk;
     if(weak(a,b)<opt)a=xk,b=yi;
     if(a!=N&&b!=N){
      double more=reserve0.signal(a,b)*scal;
      if(reserve0.cfg&16384)more-=relief.rebate[a][b]*.6;
      earned+=reserve0.correction*more;
     }
    }
    gain+=min(ceiling,earned);''')
 z=replace(z,'  if(more.b){\n   Reply::Trial','  attempt(false,more.b);\n  if(more.b){\n   Reply::Trial')
 return z.replace('limitR=.50;','limitR=.34;').replace('fade=.058','fade=.075')
if __name__=='__main__':
 from crossing import audit
 from cpu import cpumany
 z={'reserve':reserve(kagu()),'reserveN':reserve(corrected(source(),1))}
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in z.items()})
 else:print({k:len(v)for k,v in z.items()})
