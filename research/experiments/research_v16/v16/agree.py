import subprocess,glob,json,os,concurrent.futures as cf
from pathlib import Path
files=[f for d in ('c1/hard','c1/fp','c3/mixed','c3/varied') for f in sorted(glob.glob(d+'/*.in'))]
def run(f):
    p=subprocess.run(['./v16e'],stdin=open(f),capture_output=True,text=True,env=dict(os.environ,ROUTE_TL='2',ROUTE_VERBOSE='1'))
    ag=[tuple(map(float,l.split()[1:])) for l in p.stderr.splitlines() if l.startswith('agree')]
    return f,ag
res={}
with cf.ThreadPoolExecutor(5) as ex:
    for f,ag in ex.map(run,files): res[f]=ag
json.dump(res,open('agree.json','w'))
print(len(res))
