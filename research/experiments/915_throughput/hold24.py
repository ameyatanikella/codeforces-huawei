import sys,json
from pathlib import Path
root=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(root/'research/tools'))
from cfbench.families import generate
if __name__=='__main__':
 models=json.loads((root/'research/tools/cfbench/profiles.json').read_text())
 models['profiles']=[p for p in models['profiles'] if p['profile'] in (2,4,6,8,10,17,23)]
 generate(models,2489317,5,root/'bin/cf_local/cases/target24hold',3)
