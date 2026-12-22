from common import *
def make():
 z=base()
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 a='static bool retried;'
 sub(a,source('twins')+a)
 sub('    reply.write(reply.record(s,h,g));','''    if(forkProbe.run){forkProbe.result=gain/scal;return true;}
    reply.write(reply.record(s,h,g));''')
 for t in ('more,remain','backup,credit'):
  a='if(chainStep(s,w,'+t+',price,pressure,depth-1)){reply.write(way);return true;}'
  sub(a,a.replace('reply.write(way);','if(!forkProbe.run)reply.write(way);'))
 sub('   dead[arg1][arg2]=tick;','   if(!forkProbe.run)dead[arg1][arg2]=tick;')
 sub('turn(s,w,inv,-v);cell={index,tide.at,budget};return false;', 'turn(s,w,inv,-v);if(!forkProbe.run)cell={index,tide.at,budget};return false;')
 a='  if(more.b){\n   Reply::Trial'
 sub(a,'''  if(!forkProbe.run&&depth&&more.b&&backup.b&&!retried&&++forkProbe.seen%13==1&&forkProbe.produced<33000){
   int slot=chronicle.slot;
   auto test=[&](const Move&action,double value,double key){
    Prediction f;f.describe(s,w,action,g,room,value,key,price,pressure,depth);
    State trial=s;
    WindowPenalty bill=w;
    forkProbe.run=true;forkProbe.result=0;
    retried=true;
    bool works=chainStep(trial,bill,action,value,price,pressure,depth-1);
    if(works!=(forkProbe.result>0))abort();
    forkProbe.run=false;
    chronicle.slot=slot;retried=false;
    float label=float(forkProbe.result);
    fwrite(f.f,sizeof(float),44,stderr);fwrite(&label,sizeof(float),1,stderr);
   };
   test(more,remain,best);test(backup,credit,second);
   ++forkProbe.produced;
  }
'''+a)
 return z
def collect():
 n='lktwins';write(n,make());cc(n)
 for name,group in [('forktrain','five'),('forkhold','eight')]:
  trial(name,group,0,[n],2.31,63917)
  items=[p.stat().st_size for p in sorted((g/name).glob('*_'+n+'.log'))]
  assert len(items)==25 and all(x%360==0 for x in items)and sum(items)>360*1000
  print(name,sum(items)//360,min(items)//360,max(items)//360,flush=True)
if __name__=='__main__':collect()
