from closure import *
from learn import learn
def soft(z,flags=None,learned=None):
 if learned is not None:z=learn(z,learned)
 z=closure(z,flags)
 z=replace(z,'  if(penalty)return false;\n  if(!validOrder(pick.p)||fullCost(pick.p)>B)return false;', '''  if(!penalty&&!validOrder(pick.p))return false;
  if(penalty){
   if(!(mode&256))return false;
   int pos[505];for(int i=0;i<N;i++)pos[pick.p[i]]=i;
   for(int i=0;i<N;i++)for(int j:succ[i])if(pos[i]>=pos[j])return false;
  }
  if(fullCost(pick.p)>B)return false;''')
 z=replace(z,'  offerBest(pick);\n  if(!move)return false;\n  swap(s,pick);w.total=0;\n  if(!w.freeAll)w.init(s);','''  if(!penalty)offerBest(pick);
  if(!move)return false;
  swap(s,pick);w.total=penalty;
  if(!w.freeAll){
   w.init(s);
   if(penalty)for(int i=0;i<N;i++)w.prefix[i+1]=w.prefix[i]+w.D[i];
  }''')
 z=replace(z,' bool ready=false,orientation=false;', ''' bool ready=false,orientation=false;
 RNG draw{5429371};
 double heat=1.;''')
 z=replace(z,'   if(q>0)d.add(src,i,q);','''   if(mode&512)q+=T*.73*(shock[draw.next()&65535]-.578);
   if(q>0)d.add(src,i,q);''')
 z=replace(z,'  if(soft&&fraction>=collect0.start&&!(iters&(collect0.stride-1)))','  if(soft&&fraction>=collect0.start&&!(iters&(collect0.stride-1)))')
 z=replace(z,'   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));','''   invT=1.0/(T0*pow(Tend/T0,frac)*exp(adj));
   if(soft&&(collect0.mode&1024)&&frac>=collect0.start&&frac<.95){
    double part=double(collect0.size)/collect0.cap;
    invT/=1.37-.69*part;
   }''')
 z=replace(z,'  if(size<cap)return false;', '''  if(size<cap)return false;''')
 return z
def variants():
 return {'softcut':soft(kagu()),'softcutN':soft(corrected(source(),1)),'softlearn':soft(kagu(),None,128),'softlearnN':soft(corrected(source(),1),None,128)}
if __name__=='__main__':
 from cpu import cpumany
 from crossing import audit
 z=variants()
 if len(sys.argv)>1:
  cpumany(z)
  many({k+'Aud':audit(replace(v,'struct Filter{','static int debt=0;\nstruct Filter{'))for k,v in z.items()})
 else:print({k:len(v)for k,v in z.items()})
