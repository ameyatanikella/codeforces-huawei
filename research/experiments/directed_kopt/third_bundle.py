"""Compare learned static reward on two controls. Check the input switch separately."""
from group_moves import *
import likelihood
def selective():
 text=(root/'research/sources/former_names/solver_pathlk49.cpp').read_text()
 def sub(a,b=''):
  nonlocal text
  assert text.count(a)==1,(a,text.count(a));text=text.replace(a,b)
 sub('struct TwoStrings{','static bool paired;\nstruct TwoStrings{')
 sub('   chronicle.active=mobility>.26*N*N&&M<2*N;','   chronicle.active=mobility>.26*N*N&&M<2*N;\n   paired=N<=415&&M>=N;')
 sub('    if(fraction>=origin&&fraction<=.953&&d<pressure*diff){','    if(!paired&&fraction>=origin&&fraction<=.953&&d<pressure*diff){')
 sub('return depth&&two.search(', 'return paired&&depth&&two.search(')
 sub('if(soft&&!(iters&2047)){','if(soft&&paired&&!(iters&2047)){')
 return text
def third():
 return {'pathlk54':likelihood.build(1),'pathlk55':selective(),'pathlk56':likelihood.build(1,deepMove(32))}
def ready():
 x=third();check(x)
 assert len(read(['lklikely_a']))==25
 for n,z in x.items():
  assert not any(w in z for w in ('FEATURE_PATH','fopen(','EpisodeLabels','teacherLocal','getenv("MODE"'))
  if n!='pathlk55':assert 'static_assert('in z and 'likely.bias('in z
 return commit(x)
if __name__=='__main__':print(ready())
