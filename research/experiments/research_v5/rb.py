#!/usr/bin/env python3
"""rb.py OUTCSV --bin name=path,... --tl 0.72,1.1 --seeds 1,2 --dirs tests,tests2,tests3 [--workers 5] [--env K=V]"""
import argparse,concurrent.futures as cf,glob,os,re,subprocess,csv,tempfile
ap=argparse.ArgumentParser(); ap.add_argument('out'); ap.add_argument('--bin'); ap.add_argument('--tl'); ap.add_argument('--seeds')
ap.add_argument('--dirs'); ap.add_argument('--workers',type=int,default=5); ap.add_argument('--verbose',action='store_true')
a=ap.parse_args()
R='/Users/ameya/Downloads/files/routing'; SC=R+'/local_scorer'
bins=dict(x.split('=') for x in a.bin.split(','))
insts=[f for d in a.dirs.split(',') for f in sorted(glob.glob(os.path.join(R,d,'*.in')))]
tmp=tempfile.mkdtemp(dir='/private/tmp/claude-501/s/187409294177/scratchpad')
def run(b,tl,s,inst):
  path,_,arm=bins[b].partition('@')
  env=dict(os.environ,ROUTE_TL=tl,ROUTE_RNG=s,ROUTE_ARM=arm or '0')
  if a.verbose: env['ROUTE_VERBOSE']='1'
  o=f'{tmp}/{b}_{tl}_{s}_{os.path.basename(os.path.dirname(inst))}_{os.path.basename(inst)}.out'
  with open(inst) as fi,open(o,'w') as fo: r=subprocess.run([path],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=env,text=True)
  t=subprocess.run([SC,inst,o],capture_output=True,text=True).stdout
  m=re.search(r'points: ([0-9.]+)',t); ok='valid: yes' in t
  return [b,tl,s,inst.replace(R+'/',''),float(m.group(1)) if (m and ok) else 0.0,int(ok),r.stderr.replace('\n',' | ')[-600:] if a.verbose else '']
jobs=[(b,tl,s,i) for i in insts for b in bins for tl in a.tl.split(',') for s in a.seeds.split(',')]
with cf.ThreadPoolExecutor(a.workers) as ex, open(a.out,'w',newline='') as f:
  w=csv.writer(f); w.writerow(['bin','tl','seed','inst','points','valid','stderr'])
  for row in ex.map(lambda j:run(*j),jobs): w.writerow(row)
print('done',len(jobs))
