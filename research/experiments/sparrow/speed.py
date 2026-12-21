from pathlib import Path
import sys,math,csv,statistics as st,collections
d=Path(__file__).parent
b=Path('bin/sparrow')
def matrix(tag,group='blink',mark='wincheck'):
 out=collections.defaultdict(dict)
 for r in csv.DictReader((d/(tag+'.csv')).open()):
  if not r['name'].startswith(group+':'):continue
  p=b/tag/(r['case']+'_'+r['name']+'.log')
  if not p.is_file():continue
  for row in p.read_text().splitlines():
   if row.startswith(mark+' '):
    _,test,it,ac=row.split()
    out[r['case']][int(r['name'].split(':')[-1])]=(int(test),int(it),int(ac),float(r['points']))
 return out
def report(tag,base=8):
 rows=matrix(tag)
 print('window form | matches  rel iters  SEM   rel accepts  score   SEM  diff checks')
 for k in sorted(set().union(*(set(u)for u in rows.values()))):
  vals=[(x[k],x[base])for x in rows.values() if k in x and base in x and min(x[k][2],x[base][2])>0]
  if len(vals)<3:continue
  def data(i):return [math.log(a[i]/b[i]) for a,b in vals]
  def se(x):return st.stdev(x)/math.sqrt(len(x))
  t=data(1);r=data(2);a=[25*(u[3]-v[3]) for u,v in vals]
  print('%11d %8d   %+6.1f%% %5.1f   %+6.1f%%    %+6.3f %6.3f %10d'%(k,len(vals),100*math.expm1(st.mean(t)),100*se(t),100*math.expm1(st.mean(r)),st.mean(a),se(a),sum(v[k][0] for v in rows.values()if k in v)))
if __name__=='__main__':report(*sys.argv[1:2])
