from boundary import *
def blink(z):
 z=z.replace('struct WindowPenalty{', 'static int fastwindow;static ll winChecks;\nstruct WindowPenalty{')
 z=z.replace(' template<class Reject>bool run(int from,', (d/'blink.inc').read_text()+'\n template<class Reject>bool normal(int from,')
 z=z.replace('LOK[528],HIK[528],weight[528];','LOK[528]{},HIK[528]{},weight[528]{};')
 z=z.replace(' const double curve=0.11,',' fastwindow=atoi(envs("MODE","0"));\n const double curve=0.11,')
 z=z.replace(' purse.reset();closeWindows();',' fprintf(stderr,"wincheck %lld %ld %ld\\n",winChecks,iters,accepted);purse.reset();closeWindows();')
 assert 'bool packed(' in z and 'static int fastwindow' in z and 'bool normal(' in z
 return z
if __name__=='__main__':(b/'blink.cpp').write_text(blink(seal(peregrine())))
