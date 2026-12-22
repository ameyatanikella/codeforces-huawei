"""Variable-width, bounded multi-branch continuation after a proposed cut."""
from matched import compare as show_paired
from marchrelease import deepMove
from extensions import *
from balanced_clock import test
n='lklookahead'
def build(mode=None,parent=None):
 z=parent or deepMove(32)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 sub('static int extraSteps;',source('lookahead')+'static int extraSteps;')
 sub(' unsigned index=memo.mark(s,m);',''' unsigned index=memo.mark(s,m);
 int lv=prevDepth-depth;
 if(!lv)ahead.begin(index,depth);
 bool tree=ahead.explore;
 if(tree&&ahead.slots<=0)return false;''')
 sub(' turn(s,w,m,v);room-=v*pressure;', ''' double refund=0.;
 if(tree){
  --ahead.slots;++ahead.grown;
  ahead.stack[lv].m=m;ahead.stack[lv].diff=v;
  refund=relief.add(s,m);ahead.rootDebt+=refund;
 }
 turn(s,w,m,v);room-=v*pressure;''')
 sub('  const bool branch=depth&&!retried;', '  const bool branch=depth&&(tree?ahead.tokens>0:!retried);')
 sub('   if(gain>0){\n    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;', '''   if(tree&&gain>0){
    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;
    ahead.leaf(lv,s,h,g,p,gain,pressure,w);
    if(!depth||!ahead.slots||(ahead.plan&4096))continue;
   }else if(gain>0){
    if(tide.avoid(s,h,gain)||!precedenceBlock(s,h))continue;''')
 sub('  if(more.b){\n   Reply::Trial way=reply.record(s,more,g);','''  if(tree&&more.b){
   auto visit=[&](const Move&h,double allowance){
    ahead.stack[lv+1].reply=reply.record(s,h,g);
    chainStep(s,w,h,allowance,price,pressure,depth-1);
   };
   if(ahead.slots>0)visit(more,remain);
   if(backup.b&&ahead.slots>0&&ahead.tokens>0){
    --ahead.tokens;visit(backup,credit);
   }
  }else if(more.b){
   Reply::Trial way=reply.record(s,more,g);''')
 sub(' turn(s,w,inv,-v);cell={index,tide.at,budget};return false;', ''' turn(s,w,inv,-v);
 if(tree){
  ahead.rootDebt-=refund;
  if((ahead.plan&65536)&&!(ahead.grown%149))ahead.verify(s,w);
  if(lv)return false;
  if(ahead.slots==0)++ahead.full;
  if(ahead.replay(s,w)){
   if((ahead.plan&65536)&&!(ahead.accept%53))ahead.verify(s,w);
   return true;
  }
 }
 cell={index,tide.at,budget};return false;''')
 if mode is None:
  sub(' scan=2;term=.6;', ' ahead.plan=atoi(envs("STUDY","0"));scan=2;term=.6;')
  sub('purse.reset();closeWindows();',r'''auto &hk=ahead;
 fprintf(stderr,"lookahead %ld %ld %ld %ld %ld %ld %ld %ld %ld %d\n",iters,accepted,hk.calls,hk.grown,hk.full,hk.leaves,hk.accept,hk.alternate,hk.checked,hk.maxDepth);
 purse.reset();closeWindows();''')
 else:
  z=cut(z,' int maxDepth=0;\n long calls=0,leaves=',' struct Frame{Move m;int diff;')
  z=cut(z,' void verify(const State&s,const WindowPenalty&w){\n  ++checked;','} ahead;')
  z=cut(z,'  if((ahead.plan&65536)&&!(ahead.grown%149))','  if(lv)return false;')
  z=cut(z,'   if((ahead.plan&65536)&&!(ahead.accept%53))','   return true;\n  }\n }\n cell={index,tide.at,budget};')
  sub(' int plan=0;\n bool explore=false;',f' static constexpr int plan={mode};\n bool explore=false;')
  for a in ['  ++calls;','  ++leaves;', '  ++accept;', '  alternate+=best>first+1.e-12;','  maxDepth=max(maxDepth,count);','++ahead.grown;', '  if(ahead.slots==0)++ahead.full;']:sub(a)
  assert not any(w in z for w in ('abort();','STUDY','fprintf(stderr'))
 return z
def stats(tag):
 checks=0
 for q in sorted(next(iter(read([tag]).values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(int,p.read_text().split()[1:]))for p in (g/tag).glob('*_'+q+'.log')]
  checks+=sum(u[-2]for u in rows);v=list(map(st.mean,zip(*rows)))
  print(q,'iters %.2f M accept %.1fk roots %.1fk grown %.1fk full %.1fk leaves %.1fk took %.1fk better %.1fk max %d'%(v[0]*1e-6,*[x/1.e3 for x in v[1:8]],max(t[-1]for t in rows)))
 print('recomputed',checks)
def proof():
 tag='lklookproof';write(n,build());cc(n)
 trial(tag,'balance37',1,[n+':'+str(65536+x)for x in [1,2,4,8,9,16,32,64,128,256,512,1024,2048,4096]],.72,683132,include={1,2,3,5,7,8,9,11,12,13,14,15,16,17,18,20,21,22,23,25})
 stats(tag)
def pilot():
 assert len(read(['lklookproof']))==20
 tag='lklook_a'
 modes=[0,1,2,4,8,9,16,17,32,64,128,256,257,512,1024,2048,2049,2057,4096,8192,16384,393,2304]
 test(tag,'balance37',0,[n+':'+str(i)for i in modes]+['judge403035776']+['pathlk'+str(v)for v in [26,34,36,46,47,48,49,50,51,52,53,54,55,56,57,58,59]if(g/('pathlk'+str(v))).exists()],3.6,231811)
 stats(tag);report([tag])
if __name__=='__main__':
 from sixpace import use_recent
 use_recent()
 if not (f/'lklookproof.csv').exists():proof()
 pilot()
