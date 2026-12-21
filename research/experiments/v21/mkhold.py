import os,json,sys,concurrent.futures as cf
from pathlib import Path
sys.path.insert(0,'../calib')
import gen_param
src=Path('../research_shadow')
cfg=json.load(open(src/'picks2.json'))
sizes=json.load(open(src/'targets.json'))
def make(a):
 k,t=a
 o=Path(os.environ.get('BINDIR','/tmp/ic21'))/('hold'+str(k))
 o.mkdir(exist_ok=True)
 n=sizes[t]['N'];p=cfg[t][0]
 path=o/f'h{k}_{int(t):02}_N{n}.in'
 params=gen_param.parse([f'{x}={y}' for x,y in p.items()])
 path.write_text(gen_param.make(n,str(6185731+int(t)+1009*k),params))
if __name__=='__main__':
 with cf.ProcessPoolExecutor(min(6,int(os.environ.get('WORKERS','6')))) as pool:list(pool.map(make,[(k,t) for k in range(1,5) for t in cfg]))
