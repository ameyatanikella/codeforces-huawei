from common import *
from balanced_clock import test
def generate(parent=None):
 z=parent or base()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;',source('tandem')+'static bool retried;')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  tandem.plan=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('  tc=reply.entries(s,g,options,tc);','''  tc=reply.entries(s,g,options,tc);
  if(tandem.plan&512)tc=0;
  int fromT=tc;
  tc=tandem.list(s,g,options,tc,prevDepth-depth);
  bool fresh=false;''')
 sub('    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;', '''    if(gain<=(branch?second:best)||!precedenceBlock(s,h))continue;
    if(t< -fromT)++tandem.passed;''')
 sub('    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;', '''    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;
    if(t< -fromT)++tandem.won;''')
 sub('     best=gain;more=h;remain=val;arg1=x;arg2=y;','     fresh=t< -fromT;best=gain;more=h;remain=val;arg1=x;arg2=y;')
 sub('    if(chainStep(s,w,more,remain,price,pressure,depth-1)){reply.write(way);return true;}', '''    if(fresh)++tandem.stepped;
    if(chainStep(s,w,more,remain,price,pressure,depth-1)){tandem.accepted+=fresh;reply.write(way);return true;}''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"tandem %ld %lld %lld %lld %lld %lld %lld\n",iters,tandem.calls,tandem.offered,tandem.passed,tandem.won,tandem.stepped,tandem.accepted);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 n='lktandem';write(n,generate());cc(n)
 modes=[0,1,2,4,5,12,13,16,20,32,64,69,193,256,260,512,517,768]
 tag='lktandem_a'
 test(tag,'balance18',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk26','pathlk31','pathlk34','pathlk40','pathlk41','pathlk44']+[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()]+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,501728)
 for i in modes:
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a/1000,2)for a in map(st.mean,zip(*rows))])
 report([tag])
