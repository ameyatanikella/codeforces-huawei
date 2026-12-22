from common import *
def phases(rr):
 return [float(rr['s'+str(i)])for i in range(1,10)]+[float(rr['steps'])]
def delta(q):return [b-a for a,b in zip([0]+q,q)]
def gather():
 inc=k/'phase66_raw.txt'
 cases=list(csv.DictReader((k/'phase66local.csv').open()))
 obs=inc.read_text().splitlines()
 out=[]
 for j,r in enumerate(obs):
  a=r.split()
  assert len(a)==50 and a[-1]=='1',a
  row=[j//3,a[0],4.75,a[2],a[3],*sum([a[5+4*t:8+4*t]for t in range(9)],[]),a[-9],a[-7],a[-5],a[-3],a[-1]]
  out.append(dict(zip(cases[0],row)))
 with (k/'phase66cf.csv').open('w')as fp:
  w=csv.DictWriter(fp,fieldnames=cases[0]);w.writeheader();w.writerows(out)
 for fam in range(3):
  loc=[q for q in cases if int(q['family'])==fam];cf=[q for q in out if int(q['family'])==fam]
  if not cf:continue
  assert all(abs(float(q['initial'])-float(loc[0]['initial']))<1.e-5 for q in cf)
  def measure(rows):
   def med(v):return [st.median(x)for x in zip(*v)]
   return med(phases(r)for r in rows),med(delta(phases(r))for r in rows),med([float(r['v'+str(i)]) for i in range(1,10)]+[float(r['final'])]for r in rows)
  a,b,c=measure(loc);d,e,h=measure(cf)
  print(fam,len(cf),'CF/local %.3f, suggested TL %.3f, final gap %+.5f'%(d[-1]/a[-1],float(loc[0]['tl'])*d[-1]/a[-1],h[-1]-c[-1]))
  for name,u,v in [('cumulative',d,a),('attempts',e,b),('relSpeed',[x/d[-1]for x in e],[x/a[-1]for x in b])]:print(name,*['%.2f'%(x/y)for x,y in zip(u,v)])
if __name__=='__main__':gather()
