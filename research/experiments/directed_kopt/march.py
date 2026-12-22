from extensions import *
from balanced_clock import test
def develop():
 z=extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static int extraSteps;', '''struct March{
 int plan=0;long starts=0,wins=0,advanced=0,paid=0,incumbent=0;
 double fraction=0;
 bool use(const State&s,const Move&m,double diff,double near,uint64_t random)const{
  if(!plan||fraction<origin||fraction>.953||m.type)return false;
  if((plan&2)&&fraction<.40)return false;
  if((plan&4)&&fraction>.66)return false;
  if((plan&8)&&((random>>31)&3))return false;
  if((plan&16)&&relief.add(s,m)<=0.)return false;
  if((plan&32)&&diff>=0)return false;
  if((plan&64)&&diff<0)return false;
  if((plan&128)&&near<.5*extension)return false;
  if((plan&256)&&m.c-m.a<13)return false;
  return true;
 }
} march;
static int extraSteps;''')
 sub('if(depth==prevDepth)retried=false,extraSteps=8;', '''if(depth==prevDepth){
  retried=false;
  extraSteps=march.plan&512?0:march.plan&1024?2:8;
 }''')
 sub(' turn(s,w,m,v);room-=v*pressure;', ''' turn(s,w,m,v);room-=v*pressure;
 if((march.plan&2048)&&!w.total&&s.cost<=B&&s.F()>BEST_F){
  ++march.incumbent;offerBest(s);
 }''')
 sub('     --extraSteps;\n     if(chainStep(s,w,h,p*pressure,price,pressure,depth-1)){','''     --extraSteps;++march.paid;
     double received=(march.plan&8192)?.25*gain:(march.plan&16384)?-.15*extension:0.;
     if(chainStep(s,w,h,p*pressure+received,price,pressure,depth-1)){
      ++march.advanced;''')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  march.plan=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;march.fraction=frac;')
 sub('   if(!m.type){turn(s,win,m,diff);}', '''   if(!m.type){
    bool extra=false;
    if(march.use(s,m,d-pressure*diff,d+coin-pressure*diff,rng.s)){
     ++march.starts;prevDepth=layers;
     double room=pressure*diff;
     if(march.plan&4096)room+=.5*(d+coin-pressure*diff);
     if(march.plan&32768)room-=.14*extension;
     extra=chainStep(s,win,m,room,price,pressure,prevDepth);
     if(extra)++march.wins;
    }
    if(!extra)turn(s,win,m,diff);
   }''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"march %ld %ld %ld %ld %ld %ld\n",iters,march.starts,march.wins,march.paid,march.advanced,march.incumbent);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 n='lkmarch';write(n,develop());cc(n)
 modes=[0,1,2,4,8,16,18,32,34,64,128,256,512,1024,2048,4096,4112,8192,16384,32768]
 tag='lkmarch_a'
 test(tag,'balance15',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk15','pathlk23','pathlk26','pathlk27'],3.6,3152836)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a/1000,2)for a in map(st.mean,zip(*vals))])
 report([tag])
