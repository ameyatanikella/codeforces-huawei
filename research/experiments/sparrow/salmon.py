"""Measure interactions near the incumbent, after the broad sign experiment.
Four history schedules, four rescue targets, and three failure policies are
fully crossed. Mode zero keeps Skua's original schedule. Mode 48 is a
separate diagnostic that always retains rejections for the full lifetime."""
from skua import *
from gradient import combine
def parameters(j):
 a=j%4;b0=(j//4)%4;c=j//16
 opt=dict(old=['2','3','3','4'][a],memoryRamp=['0','0','1','1'][a],rate=['.56','.72','.88','1.075'][b0])
 if c==1:opt.update(expiry='2',aversion='.24')
 if c==2:opt.update(expiry='0',aversion='0.',shortlist='4')
 if c==3:opt.update(lifetime='1000000000')
 return opt
def trial(z):
 z=combine(z,dict(old='salmonBase',memoryRamp='salmonRise',rate='salmonRate',expiry='salmonAge',aversion='salmonCost',shortlist='salmonCount',lifetime='salmonLife'))
 z=z.replace('struct Filter{','''static int salmonBase,salmonRise,salmonAge,salmonCount,salmonLife;
static double salmonCost,salmonRate;
struct Filter{''')
 line='static int salmonBase,salmonRise,salmonAge,salmonCount,salmonLife;\nstatic double salmonCost,salmonRate;\n'
 z=z.replace(line,'').replace('struct Memo{',line+'struct Memo{')
 z=z.replace(' const double curve=0.11,',''' int policy=atoi(envs("MODE","0"));
 int choiceA=policy%4,choiceB=(policy/4)%4,choiceC=policy/16;
 double rates[4]={.56,.72,.88,1.075};
 salmonBase=choiceA==0?2:choiceA==3?4:3;
 salmonRise=choiceA>=2;salmonRate=rates[choiceB];
 salmonLife=choiceC==3?1000000000:4800;
 salmonAge=choiceC==1?2:choiceC==2?0:6;
 salmonCost=choiceC==1?.24:choiceC==2?0.:.6;
 salmonCount=choiceC==2?4:5;
 const double curve=0.11,''')
 z=z.replace('purse.reset();closeWindows();',r'''fprintf(stderr,"salmon %d %ld %ld %d %d %d %.3f %d %.2f %d\n",policy,iters,accepted,choiceA,choiceB,choiceC,salmonRate,timeoutR,caution,invK);purse.reset();closeWindows();''')
 for tag in ['tide.at-cell.when<salmonLife','stepK=salmonCount','oldP=salmonBase','salmonRate*(.45+frac)','fprintf(stderr,"salmon']:assert tag in z
 return z
if __name__=='__main__':
 source=trial(skua());(b/'salmon.cpp').write_text(source)
 for j in [0,1,20,26,32,47,48]:
  fixed=combine(skua(),parameters(j))
  assert 'salmon'not in fixed
  print(j,parameters(j),len(fixed))
