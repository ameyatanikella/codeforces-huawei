"""Final independent draw from the shifted family configuration."""
import sys,json
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import generate
if __name__=='__main__':
 d=Path(__file__).parent
 z=json.loads((d/'heldout.json').read_text())['config']
 folder=Path('bin/stride/levelfresh50')
 generate(z,242184166932,2,folder,6)
 next_set=(folder/'manifest.json').read_text()
 a=[r for k in ('development','heldout','fresh','reserve','check','prospect','forkset')for r in json.loads((d/(k+'.json')).read_text())['cases']]
 a+=json.loads(next_set)['cases']
 assert len(a)==400 and all(len({r[k]for r in a})==400 for k in ('seed','sha'))
 (d/'levelset.json').write_text(next_set)
