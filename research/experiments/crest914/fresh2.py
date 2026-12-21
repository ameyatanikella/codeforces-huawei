import sys
sys.path.insert(0,'research/tools')
from cfbench.families import load_config,generate
if __name__=='__main__':generate(load_config(),294473168,4,'bin/stride/crestR2_100',2)
