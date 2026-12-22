from common import *
from tutorrelease import tutor
def build(parent=None):
 z=base() if parent is None else parent.replace("if(mainPass){\n\n  recent.count=","if(mainPass){\n  recent.count=")
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static bool retried;', '''struct Beyond{
 int plan=0,budget=0,maxLength=0,best=0;double frac=0;
 long attempts=0,extra=0,finish=0,options=0,longPath=0;
 double additional=0;
} beyond;
static bool retried;''')
 sub(' if(depth==prevDepth)retried=false;', ''' if(depth==prevDepth){
  retried=false;
  beyond.budget=beyond.plan&4?8:beyond.plan&2?3:1;
 }''')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;beyond.frac=frac;')
 sub('  int span=limit+n;', '''  Move terminal;double top=-1e16,income=0;int payment=0;
  int span=limit+n;''')
 sub('    reply.write(reply.record(s,h,g));\n    turn(s,w,h,p);return true;', '''    ++beyond.options;
    if(!(beyond.plan&8)){
     if(beyond.plan==0){
      reply.write(reply.record(s,h,g));
      turn(s,w,h,p);return true;
     }
     terminal=h;income=gain;payment=p;
     goto takeGain;
    }
    // Among legal closings, keep the best offered completion.
    double key=gain;
    if(beyond.plan&16)key-=.7*bonus;
    if(beyond.plan&32)key-=.5*(invQGdummy);
    if(key>top){top=key;terminal=h;income=gain;payment=p;}
    continue;'''.replace('invQGdummy','scal*min(1.,(D-L)/80.)'))
 sub('  if(more.b){\n   Reply::Trial', ''' takeGain:
  if(terminal.b){
   auto pick=reply.record(s,terminal,g);
   int mode=beyond.plan;
   // Every completed prefix stays available. Re-open it until the best
   // new partial path has improved the previous prefix or the cap is reached.
   bool keep=!(mode&64)&&depth&&beyond.budget>0;
   if(mode&128)keep&=beyond.frac>=.46;
   if(mode&256)keep&=beyond.frac<=.72;
   if(mode&512)keep&=(tide.at&3)==0;
   if(mode&1024)keep&=relief.add(s,terminal)>0.;
   if(mode&2048)keep&=income<.6*extension;
   if(keep){
    --beyond.budget;++beyond.attempts;
    double borrow=mode&4096?.46*income:mode&8192?-.13*extension:0.;
    if(chainStep(s,w,terminal,payment*pressure+borrow,price,pressure,depth-1)){
     ++beyond.extra;
     reply.write(pick);return true;
    }
   }
   reply.write(pick);turn(s,w,terminal,payment);
   ++beyond.finish;
   int steps=prevDepth-depth+2;
   beyond.maxLength=max(beyond.maxLength,steps);
   if(steps>=7)++beyond.longPath;
   return true;
  }
  if(more.b){
   Reply::Trial''')
 sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  beyond.plan=atoi(envs("STUDY","0"));
  recent.count=''')
 sub('purse.reset();closeWindows();',r'''fprintf(stderr,"beyond %ld %ld %ld %ld %ld %ld %d\n",iters,beyond.attempts,beyond.extra,beyond.finish,beyond.options,beyond.longPath,beyond.maxLength);
 purse.reset();closeWindows();''')
 return z
if __name__=='__main__':
 # Carry the three finalists from lkonce into the next independent panel.
 # They use the same controls and the same case/seed combinations as Beyond.
 from oncerelease import options, publish
 finalists=options()
 if not all((g/q).exists()for q in finalists):publish(finalists,goal=66290)
 for name,code in finalists.items():assert (root/'research/sources/former_names'/('solver_'+name+'.cpp')).read_text()==code
 n='lkbeyond';write(n,build());cc(n)
 modes=[0,1,2,4,8,10,72,88,104,128,256,512,1024,2048,4096,4098,8192]
 tag='lkbeyond_a'
 trial(tag,'balance9',0,[n+':'+str(i)for i in modes]+['judge403035776','pathlk20','pathlk15']+list(finalists),2.76,746106)
 for i in modes:
  vals=[list(map(float,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+n+':'+str(i)+'.log')]
  print(i,*[round(a/1000,2)for a in map(st.mean,zip(*vals))])
 report([tag])
