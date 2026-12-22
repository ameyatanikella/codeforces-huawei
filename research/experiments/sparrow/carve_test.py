"""Paired continuation, every algorithm starts from exactly the same order.
Extra time here is a measure of opportunity, not a timed solution result."""
from workshop import *
from duels import read,st
import random,csv,hashlib
from concurrent.futures import ThreadPoolExecutor
styles=[0,1,2,3,4,8,10,11,16,32,34,40,64,66,72]
fields=['calls','wins','nodes','capped','duration','first','biggest','delta','initial','result','audited','tested']
def run(job):
 tag,folder,stem,source,points,style,mn,mx,cap,lim,check,save0=job
 p=b/folder/(stem+'.in')
 src=b/tag/(stem+'_'+source+'.out')
 slug=f'{stem}_{source}_{mn}-{mx}_{style}'
 out=b/save0/(slug+'.out')
 env=dict(os.environ,CARVE_MODE=str(style),CARVE_LO=str(mn),CARVE_HI=str(mx),CARVE_CAP=str(cap),CARVE_IN=str(src),CARVE_CHECK=str(check),CARVE_LIM=str(lim),ROUTE_TL='4.75')
 with p.open('rb')as h,out.open('xb')as g:
  v=sp.run([b/'carve'],env=env,stdin=h,stdout=g,stderr=sp.PIPE,timeout=30)
 assert v.returncode==0,(slug,v.stderr[:800])
 line,=[s for s in v.stderr.decode().splitlines()if s.startswith('carve ')]
 t=dict(zip(fields,map(float,line.split()[1:])))
 assert len(t)==len(fields)
 score=float(sp.check_output(['bin/scorer',p,out]).split()[-1])
 assert abs(t['initial']-points)<1.e-7 and abs(t['result']-score)<1.e-7
 assert score>=points-1.e-9 and abs(score-points*__import__('math').exp(t['delta']))<1.e-7
 return dict(case=stem,initialSource=source,style=style,lo=mn,hi=mx,cap=cap,seconds=lim,check=check,sha=hashlib.sha256(src.read_bytes()).hexdigest(),**t,increase=score-points)
def collect(label,jobs):
 random.Random(5813).shuffle(jobs)
 (b/label).mkdir()
 with ThreadPoolExecutor(7)as pool,open(d/(label+'.csv'),'x')as f:
  for i,row in enumerate(pool.map(run,jobs)):
   if not i:w=csv.DictWriter(f,list(row));w.writeheader()
   w.writerow(row);f.flush()
 return list(csv.DictReader(open(d/(label+'.csv'))))
def printout(rows):
 def total(name):return sum(float(r[name])for r in rows)
 print(len(rows),'runs',int(total('tested')),'brute permutations',int(total('audited')),'full comparisons',int(total('calls')),'solves',int(total('wins')),'wins')
 print('style range N calls(k) descents(M) capped% timed won% avg wins delta/25 max')
 arms=sorted(set((int(r['style']),int(r['lo']),int(r['hi']))for r in rows))
 for a,l,r in arms:
  q=[t for t in rows if int(t['style'])==a and int(t['lo'])==l and int(t['hi'])==r]
  def get(k):return [float(t[k])for t in q]
  dm=get('increase')
  print(a,l,r,len(q),round(sum(get('calls'))/1000,1),round(sum(get('nodes'))/1e6,1),round(100*sum(get('capped'))/sum(get('calls')),2),round(st.mean(get('duration')),4),round(100*st.mean(y>1.e-9 for y in dm),1),round(st.mean(get('wins')),2),round(25*st.mean(dm),5),round(max(dm),5),flush=True)
 if len(arms)>1:
  by={}
  for t in rows:by.setdefault((t['case'],t['initialSource']),[]).append(float(t['increase']))
  print('Retrospective best per saved order using all separate runs',25*st.mean(max(q)for q in by.values()),'cases improved',sum(max(q)>1e-9 for q in by.values()))
def go():
 data=read(['yokeCoast'])
 assert len(data)==25
 for label,audit,name in [('carveCheck',1,'v36d'),('carveCoast',0,'dunlin_min')]:
  jobs=[]
  for (t,p),g in data.items():
   for style in ([0]if audit else styles):
    for a,c in ([(3,7)]if audit else [(6,11),(12,15)]):
     jobs.append((t,'headland',p,name,float(g[name]['points']),style,a,c,100000000 if audit else 1800,.15,audit,label))
  printout(collect(label,jobs))
if __name__=='__main__':go()
