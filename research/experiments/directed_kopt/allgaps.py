from matched import compare
from common import *
import precise
from balanced_clock import test
from direct import local
n='lkgaps'
def build(mode=None,parent=None):
 z=parent or precise.narrow()
 i=z.index('struct Shuttle{');a=z[:i];z=z[i:]
 def sub(u,v):
  nonlocal z
  assert z.count(u)==1,(u,z.count(u));z=z.replace(u,v)
 v=source('allgaps')
 if mode is not None:
  v=v.replace('    ++scans;','').replace('    int original=finish;','').replace('    if(finish!=original)++rescues;','')
  if not mode&1:v=''
 sub('struct Shuttle{', 'struct Shuttle{\n '+('long scans=0,rescues=0,chosen=0,checked=0,deep=0; double seconds=0;int policy=0;'if mode is None else f'static constexpr int policy={mode};'))
 sub('  ++epoch;\n  int root=','  ++epoch;\n  int root=')
 sub('  int span=4;', '  int span=policy&2048?6:policy&4096?2:4;')
 sub('  for(int depth=0;depth<16;depth++){','''  int final[505],debt=0,acceptedDepth=-1;
  Sum stored;
  double record=0.;
  int bound=policy&1024?28:policy&512?9:16;
  for(int depth=0;depth<bound;depth++){''')
 sub('   if(low>high+span)return false;','   if(low>high+span)break;')
 sub('   double value=-1.e12,opt=0;', '   double value=-1.e12,opt=record;')
 sub('   int reach=5;', '   int reach=policy&8192?9:policy&16384?3:5;')
 l=z.index('   if(finish>=0){');r=z.index(' int batch(State&s',l)
 z=z[:l]+v+'''   if(finish>=0){
    copy_n(p,finish,final);copy_n(x.v,x.n,final+finish);copy_n(p+finish,m-finish,final+finish+x.n);
    stored=end;record=opt;debt=pay;acceptedDepth=depth;
    if(!(policy&128)&&!((policy&256)&&opt<coin+1./invT))break;
   }
   if(best<0)break;
   slot=best+x.n;
   replace(best,best+out.n,out,step);
  }
  if(acceptedDepth<0)return false;
  copy_n(final,N,s.p.data());
  s.Gi+=stored.g;s.Ei+=stored.e;s.cost=stored.bill;s.syncGE();s.rebuild(0,N-1);
  Move h;h.c=N-1;w.update(s,h,debt-w.total);
  tide.record(s);if(!w.total)offerBest(s);
  return true;
 }
'''+z[r:]
 sub('    if(!n){','    if(!n){')
 if mode is None:
  sub('  tide.record(s);if(!w.total)offerBest(s);\n  return true;\n }\n int batch(','''  ++chosen;deep+=acceptedDepth;
  if(policy&65536){
   ll g,e;fullGEi(s.p,g,e);int charge=0;
   if(g!=s.Gi||e!=s.Ei||fullCost(s.p)!=s.cost)abort();
   for(int i=0;i<N;i++){
    int u=s.p[i];if(s.pos[u]!=i||w.distance(u,i)>8)abort();
    for(int x:pred[u])if(s.pos[x]>=i)abort();
    charge+=w.distance(u,i)*w.multiplier[u];
    if(w.total&&charge!=w.prefix[i+1])abort();
   }
   if(w.total!=charge)abort();
   ++checked;
  }
  tide.record(s);if(!w.total)offerBest(s);
  return true;
 }
 int batch(''')
  sub('  return run(s,w,r,invT,price,pressure);','  double t=elapsed();int q=run(s,w,r,invT,price,pressure);seconds+=elapsed()-t;return q;')
  sub(' static Pivot dual;RNG pivotRng',' shuttle.policy=atoi(envs("STUDY","0"));\n static Pivot dual;RNG pivotRng')
  sub('purse.reset();closeWindows();',r'''auto& h=shuttle;
 fprintf(stderr,"sweep %lld %ld %ld %ld %ld %ld %.8f\n",(long long)iters,h.scans,h.rescues,h.chosen,h.checked,h.deep,h.seconds);
 purse.reset();closeWindows();''')
 sub('   if(soft&&!(iters&2047)){\n    \n    accepted+=shuttle.batch','   if(soft&&!(iters&(shuttle.policy&32768?511:shuttle.policy&131072?8191:2047))){\n    accepted+=shuttle.batch')
 z=a+z
 if mode is not None:assert not any(t in z for t in ['abort();','STUDY','fprintf(stderr'])
 return z
def stats(tag):
 count=0
 for arm in sorted(next(iter(read([tag]).values()))):
  if not arm.startswith(n+':'):continue
  data=[list(map(float,p.read_text().split()[1:]))for p in(g/tag).glob('*_'+arm+'.log')]
  v=list(map(st.mean,zip(*data)));count+=sum(t[4]for t in data)
  print(arm,'steps %.2fM scans %.0f changed %.0f used %.0f depth %.2f ms %.1f'%(v[0]/1e6,v[1],v[2],v[3],v[5]/max(1.,v[3]),v[6]*1000))
 print('checked',int(count))
def proof():
 write(n,build());cc(n);tag='lkgapsproof'
 trial(tag,'balance58',1,[n+':'+str(65536|q)for q in [1,3,131,259,128,2051,4227,33827]],.8,8226827,include={1,3,4,5,6,7,8,10,11,12,13,15,16,17,18,20,21,23,24})
 stats(tag)
def pilot():
 tag='lkgaps_a'
 from sixpace import use_recent
 use_recent()
 arms=[0,1,3,5,7,11,17,35,67,128,131,256,259,515,1027,2051,4099,8195,16387,32771,131075,33923]
 a=[n+':'+str(t)for t in arms]+['judge403035776','pathlk47~','pathlk65~']+['pathlk'+str(v)for v in [36,47,55,61,65,68,72,76,78,79,80]if(g/('pathlk'+str(v))).exists()]
 test(tag,'balance58',0,a,3.6,8431549)
 stats(tag);compare(a,[tag]);local(a,[tag])
if __name__=='__main__':
 from sequential import run
 proof();pilot();run('aftergap')
