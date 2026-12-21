"""Cost-preserving changes for handling placement charges.
Compare four changes in randomized order along each trajectory and
check all branch decisions when the high audit bit is requested.
1   Reuse the charge of an explicitly evaluated continuation.
2   Handle a singleton without a vector load.
4   Ignore the opposite window edge if it cannot be reached.
8   When every lane is clear, skip the final horizontal sum.
"""
from loon import *
from meter2 import timed,publish
def timer(flag):
 t=(d/'frost.inc').read_text()
 t=t[t.index(' RNG alt'):].replace('} frost;', '} speed;')
 t=t[:t.index('  fprintf(stderr,"frost')]+t[t.index('  if(n>1)'):]
 t=t.replace('K=8;','K=16;').replace('4,5,6,7}', '4,5,6,7,8,9,10,11,12,13,14,15}')
 t=t.replace('method=mode=atoi(envs("MODE","0"));', 'mode='+flag+';method=mode&15;')
 t=t.replace('  auto now=chrono', '  if(!(mode&16))return;\n  auto now=chrono')
 t=t.replace('fprintf(stderr,"glaze %d",n);','printf("steps %ld ac %ld timing %d",it,ok,n);')
 t=t.replace('fprintf(stderr," %.3f %.3f",a,b);','printf(" %.2f %.2f",a,b);')
 if flag!='16':t=t.replace('   printf(', '   fprintf(stderr,')
 return 'struct Wind{int method=0,mode=0;long long scans=0,visited=0;\n'+t
def cached(z,opt,audit=False):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 # Move.j is free for a type-zero rotation. The root has no stored
 # placement charge. Both the first and second child were checked in
 # this exact state before descent, with no reweighting inside it.
 sub('    // Pass the uncredited score down.', '    h.j=p; // Exact change in placement charge.\n    // Pass the uncredited score down.')
 sub(' int old=w.before(m);\n oldKey[depth]', ' oldKey[depth]')
 sub(' int v=w.delta(s,m,old,no);', ' int v='+opt+'depth!=prevDepth?m.j:w.delta(s,m,w.before(m),no);'+(
 '''\n if((speed.mode&32)&&depth!=prevDepth){++speed.visited;if(m.type||m.j!=w.delta(s,m,w.before(m),no))abort();}''' if audit else ''))
 return z
def build(z,fixed=None,custom=False):
 def sub(x,y):
  nonlocal z
  assert z.count(x)==1,(x,z.count(x))
  z=z.replace(x,y)
 dyn=fixed is None
 mask='speed.method' if dyn else str(fixed)
 if dyn:
  sub('struct WindowPenalty{',timer('16'if custom else 'atoi(envs("MODE","0"))')+'\nstruct WindowPenalty{')
  sub(' const double curve=0.11,',' speed.init();\n const double curve=0.11,')
  sub('   tick=1+timeoutR+int(iters>>10);', '   tick=1+timeoutR+int(iters>>10);if(!(iters&2047))speed.step(iters);')
  sub('purse.reset();closeWindows();','speed.show(iters,accepted);'+('' if custom else r'''fprintf(stderr,"wind %d %ld %ld %lld %lld\n",speed.mode,iters,accepted,speed.scans,speed.visited);''')+'purse.reset();closeWindows();')
 if dyn or fixed&1:z=cached(z,'(speed.method&1)&&' if dyn else '',dyn and not custom)
 if not dyn and not fixed&14:return z
 a=z.index(' template<class Reject>bool run(int from,')
 e=z.index(' template<class Reject>int delta(',a)
 base=z[a:e]
 fast=base.replace('run(int from','rapid(int old,int from')
 fast=fast.replace('  int i=from;', '''  if(('''+mask+'''&2)&&from==to){
   int d=max(LOK[from]-sh,HIK[from]+sh);
   if(d>8)return false;
   diff+=max(d,0)*weight[from];
   return !reject(diff);
  }
  int i=from;
  bool single=('''+mask+'''&4)&&(!old||sh>=8||sh<=-8);
  const short *row=sh>=0?HIK:LOK;
  short amount=abs(sh);''')
 fast=fast.replace('   V x=load(LOK+i)-short(sh),y=load(HIK+i)+short(sh);\n   V d=x>y?x:y;', '''   V d;
   if(single)d=load(row+i)+amount;
   else{
    V x=load(LOK+i)-short(sh),y=load(HIK+i)+short(sh);
    d=x>y?x:y;
   }''')
 fast=fast.replace('  diff+=sum[0]', '  if(('+mask+'&8)&&!__builtin_memcmp(&sum,&zero,sizeof sum))return !reject(diff);\n  diff+=sum[0]')
 if dyn and not custom:
  fast+=base+''' template<class Reject>bool scan(int old,int a,int b,int sh,int&diff,Reject&reject)const{
  int prev=diff;
  bool ok=rapid(old,a,b,sh,diff,reject);
  if(speed.mode&32){
   ++speed.scans;
   bool good=run(a,b,sh,prev,reject);
   if(good!=ok||(ok&&diff!=prev))abort();
  }
  return ok;
 }
'''
 else:fast=fast.replace('bool rapid(', 'bool scan(')
 t=z.index(' void update(const State&s,const Move&m,int diff)',e)
 assert z[e:t].count('!run(')==5
 z=z[:a]+fast+z[e:t].replace('!run(','!scan(old,')+z[t:]
 return z
def meter():
 z=timed(build(dunlin(),None,True),'meter')
 z=z.replace('   anneal(cur,rng,TL*cutoff,.7);','   chronicle.active=mobility>.26*N*N&&M<2*N;anneal(cur,rng,TL*cutoff,.7);')
 z=z.replace('int M=modeCF==2?4*N:modeCF?N:0;', 'int M=modeCF==2?4*N:modeCF==3?N/5:modeCF==4?0:modeCF?N:0;')
 z=z.replace('int z=1+sim.range(modeCF==2?93:270);','int z=modeCF>=3?360:1+sim.range(modeCF==2?93:270);')
 z=z[:z.index('   printf("T %.4f')]+'''   printf(" pts %.6f ok %d\\n",100*exp(BEST_F)/U,int(validOrder(BEST.p)&&fullCost(BEST.p)<=B));
   return 0;
}
'''
 i=z.index('   printf("meter p%')
 j=z.index('   chronicle.active=mobility',i)
 z=z[:i]+'''   printf("meter p%d ",modeCF);
'''+z[j:]
 z=z.replace('printf("steps %ld ac %ld timing %d",it,ok,n);','printf("i%ld timing %d",it,n);')
 z=z.replace('printf(" pts %.6f ok %d','printf(" %.3f ok %d')
 for k in ('speed.step','speed.show','chronicle.active=mobility','"meter p%','K=16','mode=16','timing %d'):assert k in z,k
 assert z.count('{')==z.count('}')and 'speed.visited'not in z
 return z
if __name__=='__main__':
 (b/'windbreak.cpp').write_text(build(dunlin()))
 publish('meter4',meter())
