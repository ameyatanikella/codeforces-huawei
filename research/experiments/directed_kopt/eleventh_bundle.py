from ninth_bundle import *
sys.path.insert(0,str(k))
import circuitrace
def race(q,plus=False):
 z=circuitrace.build(q,precise.narrow() if plus else None)
 if not plus:return z
 i=z.index('struct Impact{')
 a,z=z[:i],z[i:]
 z=cut(z,'  if(plan&4){','  for(int t=0;n<span&&t<n;t++)')
 for t,v in [('if(plan&8){','{'),('BADN&&!(plan&32)','BADN'),(' int passes=impact.mode&8192?3:impact.mode&16384?4:1;',' int passes=1;'),('if(!(plan&512))room','room'),('(plan&1024?.6:.28)','.28')]:
  assert t in z,t;z=z.replace(t,v)
 assert not q&(8192+16384)
 z=cut(z,'  int passes=1;','   for(int k=0;k<rounds;++k){','  {\n')
 z=cut(z,'   if(passes>1)t*=pass==0?','   t*=max(.12,1.-')
 if not q&524288:z=cut(z,'   if(impact.mode&524288){','   if(!w.total)offerBest(s);')
 if not q&1024:z=cut(z,'   if((impact.mode&1024)','   else if(recent.count&&r.range(6)==0)v=').replace('   else if(recent.count&&r.range(6)==0)v=', '   if(recent.count&&r.range(6)==0)v=')
 if not q&2:z=cut(z,'  if(mode&2){',' Hit sample(int u,',' }\n')
 return trim_numbers(shorten(a+z))
def choices():
 return {78:race(1026),79:race(2),80:race(2,True)}
if __name__=='__main__':
 assert 'checked 22042' in (j/'circuitrace.log').read_text()
 assert (k/'lkrace.cpp').read_text()==circuitrace.build()
 packgroup(choices(),'pre11')
