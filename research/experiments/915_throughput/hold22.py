import sys,json
from pathlib import Path
root=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(root/'research/tools'))
from cfbench.families import generate
if __name__=='__main__':
 models=json.loads((root/'research/tools/cfbench/profiles.json').read_text())
 generate(models,2212967,2,root/'bin/cf_local/cases/holdout2212',2)
