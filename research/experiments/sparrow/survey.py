from build import *
import os,subprocess as sp,csv,statistics as st,concurrent.futures as cf,collections
def run(tag,group,labels):
 root=b/('survey'+tag)
 root.mkdir(exist_ok=True)
 def measure(row):
  c=row['case']
  p=b/group/(c+'.in')
  env=dict(os.environ,START=str(b/tag/(c+'_spinnaker.out')),TARGET=str(b/tag/(c+'_'+labels+'.out')),SAMPLE=str(root/(c+'.data')))
  with p.open()as f:q=sp.run([b/'survey'],env=env,stdin=f,stdout=sp.DEVNULL,stderr=sp.PIPE)
  if q.returncode:raise ValueError((tag,c,q.stderr[:240]))
  return [(c,*map(int,l.split(',')))for l in q.stderr.decode().strip().splitlines()]
 with cf.ThreadPoolExecutor(6)as pool:
  rows=sum(pool.map(measure,[r for r in csv.DictReader(open(d/(tag+'.csv')))if r['name']=='spinnaker']),[])
 w=csv.writer(open(d/('survey'+tag+'.csv'),'w'));w.writerows(rows)
 report(rows)
def report(rows):
 print(len(rows),'changed links from',len(set(x[0]for x in rows)),'cases')
 p=list(zip(*rows))
 for i,x in enumerate(('static','in','dynamic','joint')):
  a=p[i+1]
  print(x,'med',st.median(a),'hits % at 1,3,5,12,24,48',*[round(sum(v<=k for v in a)*100/len(a),1)for k in [1,3,5,12,24,48]])
 print('any',round(100*st.mean(p[-1]),2),'distance',round(st.mean(p[-2]),2))
if __name__=='__main__':
 if len(sys.argv)>1:
  run('broad1','broad','spinnaker@8')
  run('mix1','mixed','jackdaw_min')
 else:
  (b/'survey.cpp').write_text(probe(s,(d/'forecast.inc').read_text()+(d/'survey.inc').read_text(),'survey(cur);'))
