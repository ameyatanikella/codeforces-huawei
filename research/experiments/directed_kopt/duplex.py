from common import *
from balanced_clock import test
from extensions import extend
def prototype(parent=None,mode=None):
 z=parent or extend(4)
 def sub(a,b):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 def cutfrom(a,b,insert=''):
  nonlocal z
  start=z.index(a);end=z.index(b,start+1);z=z[:start]+insert+z[end:]
 sub('static bool retried;',source('duplex')+'static bool retried;')
 sub('   double frac=(t-start)*invDur;fraction=frac;', '   double frac=(t-start)*invDur;fraction=frac;two.phase=frac;')
 sub('  if(more.b){\n   Reply::Trial','''  auto attemptBoth=[&](){return depth&&two.search(s,w,g,room,price,pressure,depth);};
  if((two.plan&128)&&attemptBoth())return true;
  if(more.b){
   Reply::Trial''')
 sub('  }\n }\n Move inv;inv.a=m.a;', '''  }
  if(!(two.plan&128)&&attemptBoth())return true;
 }
 Move inv;inv.a=m.a;''')
 if mode is not None:
  cutfrom(' int plan=0;\n double phase=0;',' struct Transfer{',f' static constexpr int plan={mode};double phase=0;\n')
  cutfrom('  void check(const State&s,const WindowPenalty&w,bool ok)const{',' };\n bool search(')
  cutfrom('      ++priced[join];','      if(!ok||trial.score<=top', '      bool ok=trial.quote(s,w,price,pressure,room,top,false);\n')
  for x in ['++admissible[join];','++accepted[gather];','bool gather=false;','gather=join;']:sub(x,'')
  assert all(w not in z for w in ['abort();','fprintf(stderr','STUDY','++priced'])
 else:
  sub(' if(mainPass){\n  recent.count=', ''' if(mainPass){
  two.plan=atoi(envs("STUDY","0"));
  recent.count=''')
  sub('purse.reset();closeWindows();',r'''auto&dx=two;
 fprintf(stderr,"two %ld %lld %lld %lld %lld %lld %lld %lld\n",iters,dx.priced[0],dx.priced[1],dx.admissible[0],dx.admissible[1],dx.accepted[0],dx.accepted[1],dx.checked);
 purse.reset();closeWindows();''')
 assert z.count('{')==z.count('}')
 return z
n='lkduplex'
def stats(tag):
 ns=read([tag]);count=0
 for q in sorted(next(iter(ns.values()))):
  if not q.startswith(n+':'):continue
  rows=[list(map(float,(g/tag/(c+'_'+q+'.log')).read_text().split()[1:]))for t,c in ns]
  count+=sum(x[-1]for x in rows)
  print(q,*[round(a/1000,2)for a in map(st.mean,zip(*rows))],flush=True)
 print('checks',int(count))
def proof():
 write(n,prototype());cc(n)
 tag='lkduplexproof'
 trial(tag,'balance4',1,[n+':'+str(65536+v)for v in [1,2,14,1026,246,322,2570]],.68,90855,include={1,2,4,8,9,10,13,14,15,16,18,20,23,25})
 stats(tag)
def pilot():
 modes=[0,1,2,4,6,8,10,14,16,18,34,64,66,128,130,256,258,512,1026,2050]
 tag='lkduplex_a'
 test(tag,'balance13',1,[n+':'+str(v)for v in modes]+['judge403035776','pathlk15','pathlk26','pathlk34','pathlk36','pathlk37'],3.6,396711)
 stats(tag);report([tag])
if __name__=='__main__':proof();pilot()
