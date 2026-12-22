"""Construct standalone solvers only from verified components."""
from matched import compare as show_paired
import basin,relink,cyclefix,contract,shards
from marketrelease import commit,deepMove,freeze
from extensions import *
from balanced_clock import test

def combine(mode=1,parent=None):
 z=relink.build(parent)
 def sub(a,b=''):
  nonlocal z
  assert z.count(a)==1,(a,z.count(a));z=z.replace(a,b)
 z=cut(z,' int mode=0,head[505],from[505],',' State path,answer;',f' static constexpr int mode={mode};\n int head[505],from[505],cuts[506],num[506],remain;\n')
 z=cut(z,' void validate(int n){\n  if(!(mode&65536))',' double eval(const State&s,int debt,')
 z=cut(z,'  longest=max(longest,seed-remain);','  if(!kept)return false;')
 z=cut(z,'  jump=max(jump,kept);','  live=answer;rebuild(live,w);')
 z=cut(z,'auto&h=relink;',' purse.reset();closeWindows();')
 for word in ['++calls;',',record=BEST_F','++attempts;','++steps;','int old=remain;', 'validate(old);','relink.mode=atoi(envs("STUDY","0"));','double startCall=elapsed();','relink.spent+=elapsed()-startCall;']:
  sub(word)
 assert not any(k in z for k in ('STUDY','abort();','fprintf(stderr'))
 return z
def check(group):
 for n,z in group.items():
  assert z.count('{')==z.count('}') and not any(t in z for t in ['STUDY','abort();','SYNTHETIC_REFERENCE','fprintf(stderr','getenv("SAVE")'])
  assert (root/'versions/compact'/(n+'.cpp')).exists()==(g/n).exists()
  print('readable',n,len(z))
if __name__=='__main__':
 check(dict(link=combine(12),recur=basin.design(mode=1),cycles=cyclefix.build(mode=32),quotient=contract.design(1),pivot=shards.design(mode=2)))
