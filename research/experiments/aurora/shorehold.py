"""One unseen original and one unseen shifted sibling per family."""
import sys,json,hashlib
from pathlib import Path
sys.path.insert(0,'research/tools')
from cfbench.families import make_job,write_json
import concurrent.futures as cf
if __name__=='__main__':
 d=Path(__file__).parent
 folder=Path('bin/stride/tidal50')
 root=16741032259
 files=['development','heldout','fresh','reserve','check','prospect','forkset','levelset','verifyset']
 prior=[json.loads((d/(k+'.json')).read_text()) for k in files]
 source=prior[-1],prior[-2]
 assert all(i['generator_sha']==hashlib.sha256(Path('research/tools/cfbench/families.py').read_bytes()).hexdigest()for i in source)
 jobs=[(folder,v['engine'],p,j,root) for j,v in enumerate(source)for p in v['config']['profiles']]
 folder.mkdir();(folder/'witness').mkdir()
 with cf.ProcessPoolExecutor(6)as ex:cases=list(ex.map(make_job,jobs))
 allrows=[w for v in prior for w in v['cases']]+cases
 for k in ['sha','seed']:assert len({w[k]for w in allrows})==len(allrows)==500
 info=dict(seed=root,configs=[v['config']for v in source],siblings=2,generator_sha=source[0]['generator_sha'],cases=cases)
 write_json(folder/'manifest.json',info);write_json(d/'tidalset.json',info)
