import sys
sys.path.insert(0,'research/tools')
from pathlib import Path
from cfbench.families import generate,load_config
if __name__=="__main__":
 generate(load_config(),97547016203,2,Path('bin/stride/guard50'),2)
