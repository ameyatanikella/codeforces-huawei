import sys
sys.path.insert(0,'research/tools')
from cfbench.families import load_config,generate
if __name__=='__main__':generate(load_config(),891475313,4,'bin/stride/crest914_100',2)
