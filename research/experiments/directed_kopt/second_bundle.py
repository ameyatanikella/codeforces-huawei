"""Test three distinct sources of information about which joins matter.

Each variant carries the same zero-allowance reopen after an improving
proposal. None reads any extra input or a stored solution.
"""
from group_moves import *
import likelihood,scouts
def second():
 parent=deepMove(32)
 return {
 'pathlk51':contract.design(16960,parent),
 'pathlk52':likelihood.build(17,parent),
 'pathlk53':scouts.build(parent,18),
 }
def ship():
 assert len(read(['lkcontractproof']))==20
 assert len(read(['lkscoutproof']))==18
 assert len((k/'better_coef.txt').read_text().split())==24
 x=second();check(x)
 for name,z in x.items():
  assert all(w not in z for w in ['FEATURE_PATH','labels.read','EpisodeLabels','teacherLocal','fopen('])
  dst=root/'bin/sparrow'/('measuresecond'+name+'_min.cpp')
  if not dst.exists():checksize('measuresecond'+name,z)
  b=dst.read_bytes()
  print('CRLF',name,len(b)+b.count(b'\n'))
  assert len(b)+b.count(b'\n')<=65536
 return commit(x)
if __name__=='__main__':print(ship())
