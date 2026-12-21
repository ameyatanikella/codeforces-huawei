from thin import *
def instrument(z=None):
 z=z or lean()
 z=one(z,'static bool retried;',inc('outcome')+'\nstatic bool retried;')
 z=one(z,' if(depth==prevDepth)retried=false;', ' Example sample(s,w,m,room,price,pressure,depth);\n if(depth==prevDepth)retried=false;')
 p=z.index('static bool chainStep(');q=z.index('// Track connections that persist',p)
 z=z[:p]+z[p:q].replace('return true;','return sample.success();')+z[q:]
 z=one(z,'  if(more.b){','''  if(more.b){
   if(backup.b&&branch&&!(Example::r.next()&7)){
    swap(more,backup);swap(remain,credit);
    arg1=s.p[more.a];arg2=s.p[more.c];
   }''')
 z=one(z,'  extension=recovery/invT;', '''  Example::frac=fraction;Example::temperature=1./(invT*scal);
  extension=recovery/invT;''')
 z=one(z,'   anneal(cur,rng,TL*','''   if(getenv("TRACE"))Example::out=fopen(getenv("TRACE"),"wb");
   anneal(cur,rng,TL*''')
 z=one(z,' string buf;',' if(Example::out)fclose(Example::out);\n string buf;')
 return z
if __name__=='__main__':build('outcome',instrument())
