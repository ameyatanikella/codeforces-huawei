from extensions import *
from double import rev
def releaseFour(plan,parent=None):
 z=rev(parent)
 # The paired exchanges use the same rotation engine. Erase checks and
 # counters only after verifying each closure and its inverse in the probe.
 z=cut(z,' int plan=0;\n long offered=',' double credit(const State',f' static constexpr int plan={plan};\n')
 z=cut(z,' void test(const State&s,const WindowPenalty&w){','} bridge;')
 z=cut(z,' int snapshot[505];int beforeTotal=w.total;', ' auto&cell=memo.saved[index>>16];')
 z=cut(z,' if((bridge.plan&65536)&&m.type){',' cell={index,tide.at,budget};')
 z=cut(z,'fprintf(stderr,"double ',' purse.reset();closeWindows();')
 z=z.replace('  bridge.plan=atoi(envs("STUDY","0"));','')
 z=z.replace('if(bridge.plan&65536)bridge.test(s,w);','')
 z=re.sub(r'\+\+bridge\.\w+;','',z)
 if not plan&4:
  z=cut(z,' int partner(const State&s,int g){','} bridge;')
  z=cut(z,'  // A failed rotation can leave','  if(more.b){')
 if not plan&1:
  z=cut(z,'    if(fraction<pivot)return;\n    if(m.type){','    double grant=coin*(lose+fraction*fraction*ramp);','    if(m.type||fraction<pivot)return;\n')
  z=z.replace('    if(m.type==2&&fraction>=pivot&&diff!=WindowPenalty::forbidden)rescue(pressure*diff);','')
 if not plan&2:z=z.replace('   if(m.type==2&&(bridge.plan&2))d+=bridge.credit(s,m);','')
 assert 'STUDY'not in z and 'fprintf(stderr'not in z and 'abort();'not in z and 'bridge.test'not in z
 assert z.count('{')==z.count('}')
 return z
