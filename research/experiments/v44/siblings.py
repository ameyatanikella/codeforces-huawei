"""Generate independently seeded, reproducible sibling panels for the next untouched test."""
import sys
sys.path.insert(0,'research/tools')
from cfbench.families import generate,load_config
if __name__=='__main__':
 for i in map(int,sys.argv[1:]):
  assert 3<=i<100
  seed=439631123-1990733*(i-3)
  generate(load_config(),seed,4,'bin/v44_study/fresh'+str(i),4)
