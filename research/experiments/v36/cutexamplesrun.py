from mentorprep import D,out,data
import csv,concurrent.futures as cf,subprocess,os
path=D/'frag';path.mkdir(exist_ok=True)
def one(pair):
 k,mode=pair
 env=dict(os.environ,EMIT=str(path/(k+'.bits')))
 if mode:
  files=[D/'drift1'/(k+'_thermalpath'+s)for s in ('',':ROUTE_RNG=93871')]
 else:
  files=[D/'ranks1'/(k+'_trellis:ROWS=1680.out')]
  env.update(TUTOR=str(out/(k+'.paths')),BATCHFILE=str(D/'ledger'/(k+'_trellis:ROWS=1680:BEG=.28.bin')))
 p=subprocess.run([D/'cutexamples',*files],env=env,stdin=(D/k.split('_')[0]/(k+'.in')).open('rb'),text=True,capture_output=True)
 assert p.returncode==0,(k,p.stderr[-130:])
cases=[r["file"]for r in csv.DictReader(open("drift1.csv"))if r["arm"]=="v27b" and int(r["file"].split('_N')[1])>=180]
assert set(cases).isdisjoint(data)
with cf.ThreadPoolExecutor(6)as pool:list(pool.map(one,[(k,0)for k in sorted(data)]+[(k,1)for k in cases]))
