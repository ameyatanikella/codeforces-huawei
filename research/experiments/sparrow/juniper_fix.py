"""Record the actual backup, even for equivalent enumerations of a cut.
A duplicate of the primary has already been tried and contributes no
choice. Do not fit such groups or rerank them in the release."""
from juniper import *
def fix(z):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x));z=z.replace(x,y)
 sub(' const bool collect=rowan.active&&depth&&!journal0.testing&&!retried;\n if(collect)rowan.len[depth]=0;\n if(depth==prevDepth)retried=false;', ''' if(depth==prevDepth)retried=false;
 const bool collect=rowan.active&&depth&&!journal0.testing&&!retried;
 if(collect)rowan.len[depth]=0;''')
 sub(' int group=0,sampled=0,', ' int repeated=0,recredit=0;\n int group=0,sampled=0,')
 sub('const Move&backup,double price,double fee){', 'const Move&backup,double price,double fee,double actual){')
 sub('rowan.probe(s,w,depth,more,backup,price,pressure);','rowan.probe(s,w,depth,more,backup,price,pressure,credit);')
 sub('  bool retry=retried;', '''  if(same(more,backup)){repeated++;return result;}
  bool retry=retried;''')
 sub('   p.first=u-(u>top);', '''   p.first=u-(u>top);
   if(p.choice==2&&part.room!=actual){
    if(abs(part.room-actual)>1.e-6)abort();
    part.room=actual;recredit++;
   }''')
 sub('  fprintf(stderr,"juniper ',r'''  fprintf(stderr,"aliases %d %d\n",repeated,recredit);
  fprintf(stderr,"juniper ''')
 sub('  if(first!=1)do{',r'''  if(first!=1){
   fprintf(stderr,"missing %d more=(%d,%d,%d) backup=(%d,%d,%d) depth=%d n=%d\n",first,more.a,more.b,more.c,backup.a,backup.b,backup.c,depth,size);
   for(int u=0;u<size;u++){auto&t=path[depth][u].m;fprintf(stderr,"choice (%d,%d,%d)\n",t.a,t.b,t.c);}
  }
  if(first!=1)do{''')
 return z
if __name__=='__main__':
 z=fix(sample(safe_run(diagnostic(dunlin()))))
 assert z.count('{')==z.count('}')and z.count('rowan.check(')==1
 (b/'juniper.cpp').write_text(z)
