from mentorprep import data,D,out
import collections as co,csv,os,sys,math,concurrent.futures as cf,subprocess
def one(k):
 env=dict(os.environ,TUTOR=str(out/(k+'.paths')),BATCHFILE=str(D/'ledger'/(k+'_trellis:ROWS=1680:BEG=.28.bin')))
 q=subprocess.run([D/'radius',D/'ranks1'/(k+'_trellis:ROWS=1680.out')],stdin=(D/k.split('_')[0]/(k+'.in')).open('rb'),text=True,capture_output=True,env=env)
 assert not q.returncode,(k,q.returncode,q.stderr[-250:])
 return k,q.stdout
cols='freq begin end gain slot distance selfdistance smaller larger shell runs selfruns ahead sloterr known slotfreq offset rows'.split()
if len(sys.argv)==1:
 with cf.ThreadPoolExecutor(6)as pool,open('metric1.csv','w')as f:
  w=csv.writer(f);w.writerow(['file','idx',*cols])
  for k,stream in pool.map(one,sorted(data)):
   idx=0
   for line in stream.splitlines():
    if line=='END':idx+=1
    else:
     assert len(line.split())==len(cols)
     w.writerow([k,idx,*line.split()])
rows=co.defaultdict(list)
for r in csv.DictReader(open('metric1.csv')):
 rows[r['file'],r['idx']].append({k:float(r[k])for k in cols})
assert len(rows)==646
for v in rows.values():
 assert v[-1]['distance']==0 and v[-1]['selfdistance']==0 and v[-1]['runs']==0
 assert all(r['selfdistance']>=1 and r['distance']<=r['selfdistance'] and 0<=r['ahead']<=r['shell'] for r in v[:-1])
 count=0
 for r in v:
  count=0 if not r['distance']else count+1
  r['absent']=count
  r['newedge']=int(not r['known'])
  r['newslot']=int(not r['slotfreq'])
  r['illegalstep']=int(r['ahead']>0)
  r['cell']=int(r['distance']==0)
for cases in [list(rows.values()),[w for w in rows.values()if w[0]['freq']<=2],[w for w in rows.values()if w[0]['freq']>=5]]:
 weights=[w[0]['gain']for w in cases]
 def avg(v):return sum(q*r for q,r in zip(v,weights))/sum(weights)
 print(len(cases),'targets. Weighted means at slots, maximum, P(max <= 0 1 2 3 4 6 8 12 16 24 40 80)')
 for k in 'distance selfdistance smaller larger shell absent runs selfruns ahead sloterr newedge newslot illegalstep cell'.split():
  maxima=[max(r[k]for r in w)for w in cases]
  print(k,round(avg([sum(r[k]for r in w)/len(w)for w in cases]),4),round(avg(maxima),3),*[round(avg([m<=j for m in maxima]),4)for j in [0,1,2,3,4,6,8,12,16,24,40,80]])
