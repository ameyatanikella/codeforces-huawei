from pack2 import *
from replaylink import data
from verifyfan import withfan
import vacancy
def compact(m,starting=None):
 z=vacancy.build()
 z=cut(z,' int plan=0;\n double spent=0;',' int size,len,order[28]')
 z=cut(z,'   if(plan&65536){','   if(!good||!ok)')
 z=cut(z,' auto&ex=vacancy;',' purse.reset();closeWindows();')
 z=cut(z,'   ++passed;deep=max','   return true;')
 z=cut(z,' vacancy.plan=atoi',' for(;;iters++)')
 for a in ['++attempted;','++expanded;','++exact;','double startCall=elapsed();','vacancy.spent+=elapsed()-startCall;']:
  assert z.count(a)==1,a;z=z.replace(a,'')
 z=z.replace('if((plan&65536)||ok)','if(ok)').replace('if(!plan||frac<','if(frac<').replace(' } carried;',' };')
 z=z.replace('operator[]','job').replace('(*this)[b-1]','job(b-1)').replace('(*this)[b+len]','job(b+len)')
 z=z.replace('if(!good||!ok)','if(!good)')
 for bit,a,b in [(8,'3','2'),(256,'22','9'),(256,'36','10'),(16,'1.','.48'),(32,'0','dual'),(64,'12','6'),(128,'14','3'),(1024,'.45','1.')]:
  z=z.replace('plan&'+str(bit)+'?'+a+':'+b,a if m&bit else b)
 if m&32:
  z=cut(z,'   double dual=res[s->p','   double key=raw')
 for bit in (4,512):
  test='  if(plan&'+str(bit)+')'
  if m&bit:z=z.replace(test,'  ')
  else:z=cut(z,test,'  if(plan&512)' if bit==4 else '  for(int i=0;i<n&&remaining')
 z=z.replace('plan&1?1:plan&2?1+r->range(4):clamp(coalFwd[s->p[a]],1,7)','1' if m&1 else '1+r->range(4)' if m&2 else 'clamp(coalFwd[s->p[a]],1,7)')
 if starting:
  assert z.index('struct Vacancies')>z.index('static inline bool fan')
  z=withfan(z)
 assert not any(a in z for a in ['plan&','STUDY','abort();','fprintf(stderr','plan=', 'vacancy.spent','(plan'])
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 for n in [1,256,32,512,4]:print(n,len(compact(n)))
