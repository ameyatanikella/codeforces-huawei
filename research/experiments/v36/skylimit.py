"""Long-budget diagnostic on the strongest orders recorded so far. No contest timings."""
import collections as co,statistics as st,sys,csv,os,subprocess as sub,hashlib,concurrent.futures as cf
from pathlib import Path
root=Path(os.environ['D']);p=Path('../research_v20/bench_shadow_holdout')
name,seconds,*apps=sys.argv[1:]
where=root/name;where.mkdir(exist_ok=True)
groups=os.environ.get('PANEL','checkpoint longshh standard1 long36 standard2 stagecheck1 longcurr').split()
choices=co.defaultdict(list)
for a in groups:
 for r in csv.DictReader(open(a+'.csv')):
  if r['file'].startswith('shh')and int(r['valid']):
   k=r['file'];f=root/a/(k+'_'+r['arm']+'.out')
   if f.is_file():choices[k].append((float(r['points']),a,r['arm'],f,r['sha256']))
assert len(choices)==25
def score(k,f):
 d=sub.check_output([root/'score',p/(k+'.in'),f],text=True)
 return float(d.split()[-1])
def check(k):
 v,a,t,f,d=max(choices[k])
 assert d==hashlib.sha256(f.read_bytes()).hexdigest()
 assert abs(v-score(k,f))<1e-9
 return v,a,t,f,d
def res(k,arm):
 base,label,ref,src,d=check(k)
 dst=where/(k+'_'+arm+'.out')
 b,*args=arm.split(':')
 # Skip only the structurally trivial local replicas with identical outputs across all saved arms.
 if max(choices[k])[0]-min(choices[k])[0]<1e-9:
  dst.write_bytes(src.read_bytes())
  return k,label,ref,base,arm,'skipped',base,0.,d
 with open(p/(k+'.in'),'rb')as fi, open(dst.with_suffix('.err'),'wb')as fe:
  r=sub.run([root/b,src],stdin=fi,stderr=fe,stdout=sub.PIPE,env=dict(os.environ,ROUTE_TL=seconds,SAVE=str(dst),**dict(arg.split('=',1)for arg in args)),text=True)
 if r.returncode:raise ValueError((k,arm,r.stdout,r.returncode))
 q=score(k,dst)
 log=list(map(float,r.stdout.split()))
 assert abs(q-log[-2])<1e-8 and abs(base-log[-3])<1e-8 and q>base-1e-9
 return k,label,ref,base,arm,r.stdout.strip(),q,q-base,hashlib.sha256(dst.read_bytes()).hexdigest()
rows=co.defaultdict(dict)
jobs=[(k,arm)for k in sorted(choices) for arm in apps]
with cf.ThreadPoolExecutor(int(os.environ.get('WORKERS',6))) as ex,open(name+'.csv','w')as f:
 w=csv.writer(f)
 w.writerow('file set ref base arm data final gain sha256'.split())
 for r in ex.map(lambda x:res(*x),jobs):
  rows[r[0]][r[4]]=r[7]
  w.writerow(r);f.flush()
base=sum(max(h)[0]for h in choices.values())
print('Retrospective starting total',base)
for a in apps:
 v=[row[a]for row in rows.values()]
 print(a,'gain',round(sum(v),7),'sum',round(base+sum(v),7),'count',sum(z>0 for z in v),'best',round(max(v),5))
print('Any diagnostic variant',base+sum(max(row.values())for row in rows.values()))
