from release7 import *
def frontier(z,m=None):
 z=section(z,'static '+('int'if 'static int retried;'in z else 'bool')+' retried;', 'static constexpr int scene=', (D/'frontier.inc').read_text())
 z=section(z,' if(depth==prevDepth)retried=', ' unsigned index=memo.mark', ' if(depth==prevDepth)pending.start(depth);\n')
 z=section(z,'  const bool branch=depth&&', '  double second=', '  const bool branch=depth&&pending.left>0;\n')
 z=replace(z,'  if(more.b){\n   Reply::Trial way=', '''  if(more.b){
   pending.save(depth,second,best,credit,backup,more);
   Reply::Trial way=''')
 z=section(z,'   if(backup.b&&','    Reply::Trial way=reply.record(s,backup,g);','   if(backup.b&&pending.take(depth)){\n')
 z=replace(z,'fraction=frac;', 'fraction=frac;pending.phase=frac;')
 if m is None:z=replace(z,' propagateWindows();',' pending.mode=atoi(envs("TRIAL","0"));propagateWindows();')
 else:z=replace(z,' int mode=0,left=0,choice=0;',f' static constexpr int mode={m};int left=0,choice=0;')
 return z
if __name__=='__main__':
 from crossing import audit
 from cpu import cpu
 z=frontier(route())
 n=frontier(route(True))
 a=audit(replace(z,'struct Filter{','static int debt=0;\nstruct Filter{'))
 if 'build'in sys.argv:many({'cpu_frontier':cpu(z),'cpu_frontierN':cpu(n),'frontierAud':a})
 else:print(len(z),len(n))
