from pathlib import Path
import os,sys,json,concurrent.futures as cf
sys.path.insert(0,'../calib')
import gen_param as g
p=Path('../research_shadow')
base=Path(os.environ['D'])
cfg=json.load(open(p/'picks2.json')); sizes=json.load(open(p/'targets.json'))
def make(j):
 group,t,seed=j
 root=base/group;root.mkdir(exist_ok=True,parents=True)
 n=int(sizes[str(t)]['N'])
 x=root/f'{group}_{t:02}_N{n}.in'
 d=g.parse([f'{k}={v}'for k,v in cfg[str(t)][0].items()])
 x.write_text(g.make(n,str(seed),d))
if __name__=='__main__':
 name,seed,count=sys.argv[1:]
 with cf.ProcessPoolExecutor(7) as e:list(e.map(make,[(name+str(r),t,int(seed)+t+1013*r) for r in range(int(count)) for t in range(1,26)]))
