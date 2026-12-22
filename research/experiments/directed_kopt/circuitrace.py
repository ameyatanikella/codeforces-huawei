from matched import compare as paired_run
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lkrace'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 mem=source('impact')
 if mode is not None:
  mem=mem.replace(' int mode=0;',f' static constexpr int mode={mode};').replace(' long visits=0,used=0,waves=0,depth=0;','').replace('++visits;','').replace('++used;','')
 sub('static bool retried;',mem+'static bool retried;')
 sub(' turn(s,w,inv,-v);cell=', ''' turn(s,w,inv,-v);
 if(impact.mode&&!(impact.mode&4)&&(depth==prevDepth||(impact.mode&8))&&!(index&(impact.mode&16?0:7)))impact.track(s,m);
 cell=''')
 sub('  if(more.b){\n   Reply::Trial way=', '''  if(more.b){
   if((impact.mode&4)&&!(index&3))impact.track(s,more);
   Reply::Trial way=''')
 v=source('circuit')
 def sub_c(a,b):
  nonlocal v
  assert v.count(a)==1,(a,v.count(a));v=v.replace(a,b)
 sub_c(' int plan=0,at[505]', ' static constexpr int plan=8;int at[505]')
 sub_c('++visits;n=0;insert(BADN','''++visits;n=0;
  if(impact.n&&!(impact.mode&32))insert(impact.latest[(impact.n-1-r.range(min(256,impact.n)))&255]);
  else insert(BADN''')
 sub_c('int span=min(N,plan&1?8:plan&2?55:20);','int span=min(N,impact.mode&64?10:impact.mode&128?52:20);')
 sub_c('   for(int j=0;j<3;j++){','''   if(impact.mode&&!(impact.mode&256))for(int j=0;j<4;j++){
    auto h=impact.sample(u,r);
    if(h.peer>=0){insert(h.peer);insert(s.at(s.pos[h.head]-1));}
   }
   for(int j=0;j<((impact.mode&512)?1:3);j++){''')
 sub_c('   if(recent.count&&r.range(6)==0)v=', '''   if((impact.mode&1024)&&impact.count[u]&&r.range(3)==0)v=impact.sample(u,r).head;
   else if(recent.count&&r.range(6)==0)v=''')
 sub_c('  int rounds=plan&16?256:plan&64?4096:1024;', '''  int rounds=impact.mode&2048?512:impact.mode&4096?2048:1024;''')
 sub_c('  for(int k=0;k<rounds;++k){', '''  int passes=impact.mode&8192?3:impact.mode&16384?4:1;
  if(passes>1)rounds=max(256,rounds/(impact.mode&8192?1:passes));
  for(int pass=0;pass<passes;pass++){
   if(pass){s=keep;w=tab;if(impact.mode&32768)gather(s,r);}
   ++impact.waves;
   for(int k=0;k<rounds;++k){''')
 sub_c('double t=(plan&128?.95:plan&256?2.85:1.78)/invT;', '''double t=(impact.mode&131072?2.65:impact.mode&262144?1.27:1.78)/invT;
   if(passes>1)t*=pass==0?1.45:pass+1==passes?.72:1.;''')
 sub_c('   ++moved;++steps;tide.record(s);','''   ++moved;++steps;tide.record(s);
   if(impact.mode&524288){
    insert(s.at(m.a-1));insert(s.p[m.c]);insert(s.p[m.a+m.c-m.b]);
   }''')
 sub_c('   if((plan&65536)&&!(moved&15))validate(s,w);','   if((impact.mode&65536)&&!(moved&15))validate(s,w);')
 sub_c('  if(!(plan&2048)||!moved){s=keep;w=tab;}else chosen=moved;','  }\n  s=keep;w=tab;')
 sub_c('if(plan&65536)validate(s,w);','if(impact.mode&65536)validate(s,w);')
 if mode is not None:
  v=cut(v,' long calls=0,',' State keep;')
  v=cut(v,' void validate(const State&s',' int run(State&s')
  for a in ['  double start=elapsed(),best=BEST_F;++calls;', '++tried;', '++steps;','if((impact.mode&65536)&&!(moved&15))validate(s,w);','++saved;','if(impact.mode&65536)validate(s,w);','++taken;','records+=BEST_F>best+1.e-13;', 'spent+=elapsed()-start;', '++impact.waves;']:
   assert a in v,a;v=v.replace(a,'')
 sub('static void anneal(State&s',v+'static void anneal(State&s')
 sub(' static Pivot dual;RNG pivotRng',' RNG localChain(rng.s^0xd6b88aa9476ULL);\n static Pivot dual;RNG pivotRng')
 sub('   if(soft&&frac>=archStart','''   if(soft&&frac>.12&&frac<.958&&!(iters&(impact.mode&1048576?4095:16383)))
    accepted+=circuit.run(s,win,localChain,invT,price,pressure,deadline);
   if(soft&&frac>=archStart''')
 if mode is None:
  sub(' RNG localChain(rng.s',' impact.mode=atoi(envs("STUDY","0"));RNG localChain(rng.s')
  sub('purse.reset();closeWindows();',r'''auto& cc=circuit;
 fprintf(stderr,"impact %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %ld %.9f\n",iters,accepted,cc.calls,cc.tried,cc.steps,cc.taken,cc.records,cc.saved,cc.checked,impact.visits,impact.used,impact.waves,cc.spent);
 purse.reset();closeWindows();''')
 else:assert all(q not in z for q in ['abort();','STUDY','fprintf(stderr'])
 return z
def stats(tag):
 checks=0
 for arm in sorted(next(iter(read([tag]).values()))):
  if not arm.startswith(n+':'):continue
  obs=[list(map(float,path.read_text().split()[1:])) for path in (g/tag).glob('*_'+arm+'.log')]
  x=list(map(st.mean,zip(*obs)));checks+=sum(y[8]for y in obs)
  print(arm,'steps %.2fM visits %.0f used %.0f moves %.0f adopted %.1f best %.1f time %.2fms'%(x[0]/1e6,x[9],x[10],x[4],x[5],x[6],x[12]*1000))
 print('checked',int(checks))
def proof():
 tag='lkraceproof';write(n,build());cc(n)
 trial(tag,'balance53',1,[n+':'+str(65536+t)for t in [1,2,4,8,32,1024,8192,16384,524288,1048576]],.75,584539,include={1,3,4,5,6,7,8,10,11,12,13,15,16,17,18,20,21,23,24})
 stats(tag)
def pilot():
 assert len(read(['lkraceproof']))==19
 tag='lkrace_a'
 from sixpace import use_recent
 use_recent()
 arms=[0,1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,131072,262144,524288,1048576,1026,9216,49152,525312]
 test(tag,'balance53',0,[n+':'+str(t) for t in arms]+['judge403035776']+['pathlk'+str(v)for v in [36,47,55,61,65,68,70,72,73,74]if(g/('pathlk'+str(v))).exists()],3.6,6298379)
 stats(tag);report([tag])
if __name__=='__main__':
 from sequential import run
 proof();pilot()
 run('racepost')
