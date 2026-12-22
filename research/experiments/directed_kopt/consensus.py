from common import *
from balanced_clock import test
def develop(parent=None):
 z=parent or base()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static int multiK,nShift;','static bool restoreLink(int,int&,uint64_t);\nstatic int multiK,nShift;')
 sub(' if(int(a>>46&7)<oldP&&recent.count>=4){',' if(restoreLink(u,v,a))e=v;\n else if(int(a>>46&7)<oldP&&recent.count>=4){')
 sub('static void anneal(State&s',source('consensus')+'''static bool restoreLink(int u,int&v,uint64_t coin){return priorTours.restore(u,v,coin);}
static void anneal(State&s''')
 sub(' if(mainPass){\n  recent.count=',''' if(mainPass){
  priorTours.mode=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('    if(frac>=.12&&frac<.959)relief.update(s,frac);','''    if(frac>=.12&&frac<.959){
     relief.update(s,frac);
     priorTours.build(s,net,frac,scal,relief.rebate);
    }''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"support %ld %ld %d %d %.6f\n",iters,accepted,priorTours.episodes,priorTours.proposed,priorTours.spent);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 n='lkconsensus';write(n,develop());cc(n)
 modes=[0,1,2,4,8,16,32,64,128,256,384,512,640,1024,2048,4096,4224,10240,12288]
 tag='lksupport_a'
 test(tag,'balance20',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk26','pathlk34','pathlk35','pathlk36','pathlk37','pathlk40','pathlk41','pathlk44']+[t for t in ['pathlk45','pathlk46','pathlk47'] if (g/t).exists()]+[q for q in ('pathlk48','pathlk49','pathlk50') if (g/q).exists()],3.6,726143)
 for i in modes:
  rows=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a*b,3)for a,b in zip(map(st.mean,zip(*rows)),[1e-6,.001,1,.001,1e3])])
 report([tag])
