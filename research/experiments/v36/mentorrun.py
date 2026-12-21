from mentorprep import D,out,data
import os,sys,csv,collections as co,subprocess,statistics as st,concurrent.futures as cf
name,app,*arm=sys.argv[1:]
def one(pair):
 k,a=pair
 env=dict(os.environ,TUTOR=str(out/(k+'.paths')),BATCHFILE=str(D/'ledger'/(k+'_trellis:ROWS=1680:BEG=.28.bin')),**dict(x.split('=')for x in a.split(':')[1:]))
 if app!='mentor':
  env.update(LEARNFILE=str(out/(k+'_'+a+'.dat')))
 q=subprocess.run([D/app,D/'ranks1'/(k+'_trellis:ROWS=1680.out')],stdin=(D/k.split('_')[0]/(k+'.in')).open('rb'),text=True,capture_output=True,env=env)
 assert not q.returncode,(k,a,q.returncode,q.stderr[-250:])
 return [[k,a]+list(map(float,l.split()))for l in q.stdout.splitlines()]
fields='file arm n freq left right span gaps cuts gain cost weak draws region possible valid minmiss choices cap trials recovered'.split()
with cf.ThreadPoolExecutor(6)as pool, open(name+'.csv','w')as f:
 w=csv.writer(f);w.writerow(fields);rows=co.defaultdict(list)
 for rr in pool.map(one,[(k,a)for k in sorted(data)for a in arm]):
  for r in rr:w.writerow(r);rows[r[1]].append(dict(zip(fields[2:],r[2:])))
  f.flush()
def view(k,t):
 if not t:return
 v=sum(r['gain']for r in t)
 def mean(f):return round(sum(f(r)*r['gain']for r in t)/v,4)
 print(k,len(t),round(v*.25,4),*[mean(lambda r:r[x])for x in ('freq','span','cuts','gaps')],*(mean(lambda r:r[x]/r['draws'])for x in ('region','possible','valid','choices','cap')),mean(lambda r:1-(1-r['valid']/r['draws'])**100),mean(lambda r:r['valid']>0),mean(lambda r:r['recovered']/max(1,r['trials'])))
print('setting cases sum/4 | weighted freq span cuts gaps | inside segmented traversable lostChoices lostCap | have100 haveAny recovered')
for a,t in rows.items():
 view(a,t)
 for i,(l,h) in enumerate([(1,2),(2,6),(6,20),(20,900)]):view(a+'_'+str(l),[r for r in t if l<=r['freq']<h])
