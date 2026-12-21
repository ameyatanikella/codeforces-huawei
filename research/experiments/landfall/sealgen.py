import sys,copy,json,random
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import generate,load_config
if __name__=='__main__':
 folder,seed=sys.argv[1:];seed=int(seed)
 z=load_config()
 generate(z,seed,4,Path('bin/stride')/folder,8)
