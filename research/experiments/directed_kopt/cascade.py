from pack2 import cut
from vacancy import source,stats,write,cc,trial,report
import vacancy
def make():
 z=vacancy.build()
 z=cut(z,' bool available(int a){',' ll correction(){',source('cascade'))
 z=cut(z,' bool legal(){\n  ++epoch;','  t.c+=correction();',source('cascade2'))
 z=cut(z,'   int tmp[10];','   s->cost+=t.c;', '   transfer(s->p);\n')
 z=cut(z,'  int scan=plan&64?12:6;','  return false;\n }\n int batch(',source('cascade3'))
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('int operator[](int a)const','int job(int a)const')
 sub('    for(int i=0;i<size;i++)copy_n(s->p.begin()+order[i],len,q.begin()+order[(i+1)%size]);','    transfer(q);')
 sub('  if(size>=(plan&8?3:2)&&seal(sum))return true;','''  if(size>=(plan&8?3:2)){
   int b=order[0];
   if(seal(sum,b))return true;
   if(!(plan&32768))for(int i=1;i<=(plan&4096?3:1);i++){
    if(seal(sum,b+i)||seal(sum,b-i))return true;
   }
   dest[0]=b;
  }''')
 sub('struct Way{int k;double key;Sum delta;}', 'struct Way{int k,dst;double key;Sum delta;}')
 sub('auto trySlot=[&](int b){','auto trySlot=[&](int b,int d){')
 sub('if(!available(b))return;', 'if(!available(b,d))return;')
 sub('if(top[i].k==b)return;','if(top[i].k==b&&top[i].dst==d)return;')
 sub('if(!assign(t,a,b))return;', 'if(!assign(t,a,b,d))return;')
 sub('top[i]={b,key,t};','top[i]={b,d,key,t};')
 sub('size=1;order[0]=a;', 'size=1;order[0]=dest[0]=a;')
 sub('for(int i=0;i<(plan&128?14:3);i++){','for(int i=0;i<(plan&128?5:1);i++){')
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 n='lkcascade';write(n,make());cc(n)
 trial('lkcascadeproof','six',1,[n+':'+str(65536+x)for x in [5,2,256,32,4096,16386]],.75,995512,[1,3,5,6,7,8,9,10,12,14,17,18,21,25])
 stats('lkcascadeproof',n)
 modes=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768]
 trial('lkcascade_a','balance1',1,[n+':'+str(i)for i in modes]+['judge403035776','pathlk17','pathlk15'],2.85,763084)
 stats('lkcascade_a',n);report(['lkcascade_a'])
