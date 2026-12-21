import sys
sys.path.insert(0,'research/tools')
from cfbench.families import load_config,generate
if __name__=='__main__':generate(load_config(),519475926,4,'bin/stride/crestR3_100',2)
