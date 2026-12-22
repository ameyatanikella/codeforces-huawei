"""Verified releases for direct C++23 judge comparisons."""
from workshop import *
import twill,cordage,json,hashlib
def sweep(z):
 return twill.make(z,['center'])
def follow(z,mode=None):
 live=mode is None
 tag='struct Further{'+('int mode=0;long long chances=0,attempts=0,success=0,undo=0;'if live else 'static constexpr int mode='+str(mode)+';')+'bool used=false;} onward;\n'
 def sub(a,h):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,h)
 sub('static bool retried;',tag+'static bool retried;')
 sub('if(depth==prevDepth)retried=false;', 'if(depth==prevDepth)onward.used=retried=false;')
 if live:
  sub(' T_START=chrono::steady_clock::now();',' T_START=chrono::steady_clock::now();onward.mode=atoi(envs("MODE","0"));')
  sub('purse.reset();closeWindows();','''purse.reset();closeWindows();
 fprintf(stderr,"onward %lld %lld %lld %lld %ld %ld\\n",onward.chances,onward.attempts,onward.success,onward.undo,iters,accepted);''')
 a='    reply.write(reply.record(s,h,g));\n    turn(s,w,h,p);return true;'
 h='''    // This rotation already pays the full debt. Try to improve it by
    // reopening a weak link. The next search has no thermal allowance.
    auto trial=reply.record(s,h,g);
    if(onward.mode&&depth>0&&!onward.used&&!retried){
     CHANCES
     unsigned allow=onward.mode&2?7:onward.mode&4?1:onward.mode&8?0:3;
     if(!(index&allow)&&(gain<((onward.mode&16)?.065:(onward.mode&32)?100.:.23)*scal)){
      onward.used=true;
      START
      double top=p*pressure-((onward.mode&64)?.035:(onward.mode&128)?-.018:.006)*scal;
      if(chainStep(s,w,h,top,price,pressure,depth-1)){
       WIN
       reply.write(trial);return true;
      }
      MISS
     }
    }
    reply.write(trial);
    turn(s,w,h,p);return true;'''
 for k,v in dict(CHANCES='onward.chances++;',START='''onward.attempts++;
      State temp;int owe=w.total;
      if(onward.mode&32768)temp=s;''',WIN='''onward.success++;
       if(onward.mode&32768){
        State y;y.init(s.p);int bill=0;
        if(y.cost!=s.cost||y.Gi!=s.Gi||y.Ei!=s.Ei||s.cost>B||y.pos!=s.pos||y.PO!=s.PO||y.PP!=s.PP)abort();
        for(int t=0;t<N;t++){
         int u=s.p[t];
         for(int v:pred[u])if(s.pos[v]>=t)abort();
         if(!w.freeAll)bill+=w.multiplier[u]*w.distance(u,t);
        }
        if(bill!=w.total)abort();
       }''',MISS='''onward.undo++;
      if((onward.mode&32768)&&(s.cost!=temp.cost||s.Gi!=temp.Gi||s.Ei!=temp.Ei||s.pos!=temp.pos||s.p!=temp.p||s.PO!=temp.PO||s.PP!=temp.PP||w.total!=owe))abort();''').items():
  assert h.count(k)==1;h=h.replace(k,v if live else'')
 sub(a,h)
 return z
def proposals():
 a=dunlin()
 choices=json.load(open(d/'cordage_frozen.json'))
 third=cordage.make(a,choices['options'],choices['axes'])
 batch=dict(sheathbill=sweep(a),oilbird=follow(a,1))
 if not choices['mask'] or third in batch.values():third=follow(sweep(a),1)
 batch['sandgrouse']=third
 return batch
def ready():
 names=[]
 for n in ['sheathbill','oilbird','sandgrouse']:
  p=Path('versions/compact',n+'.cpp')
  exe=b/(n+'_min')
  if p.exists()and exe.exists()and (b/(n+'_peak.out')).exists():
   assert p.read_bytes()==exe.with_suffix('.cpp').read_bytes()
   names.append(n+'_min')
 return names
if __name__=='__main__':
 if 'publish'in sys.argv:
  batch=proposals()
  print('Sandgrouse frozen terms',json.load(open(d/'cordage_frozen.json'))['axes'],flush=True)
  release(batch,level=618,goal=65970)
  print('Ready',ready(),flush=True)
 else:save('onward',safe(follow(dunlin())))
