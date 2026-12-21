"""Check every solver output and report on scans of all gap types."""
from release_pairs import *
b=Path('bin/sparrow')
def measure(tags):
 rows=defaultdict(dict)
 for tag in tags:
  for v in csv.DictReader((d/(tag+'.csv')).open()):
   c,n,s=v['case'],v['name'],float(v['points'])
   assert s>0,(tag,c,n)
   if not n.startswith('confluence:'):continue
   l=next(x for x in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if x.startswith('confluence '))
   steps,paid,fans,cuts,checks,hit,chosen,offer,direct,both=map(int,l.split()[1:])
   m=int(n.partition(':')[-1])
   assert 0<=direct+both<=offer<=min(hit,chosen) and chosen<=fans and 0<=hit<=cuts<=4*fans
   if not m&3:assert hit==0
   if m&32768:assert checks==cuts//256
   else:assert checks==0
   rows[tag,c][m&32767]=[25*s,100*math.log(steps),100*math.log(paid),fans,cuts,checks,hit,chosen,offer,direct,both]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(v)==modes for v in rows.values())
 print(len(rows),'cases',len(modes),'arms',sum(r[5]for x in rows.values()for r in x.values()),'verified')
 print('mode  improvement   SE  W/L work% accept% targeted% chosen% win% viaRepair% panels')
 for m in modes:
  x,l,k=map(list,zip(*([a-b for a,b in zip(r[m][:3],r[0][:3])]for r in rows.values())))
  f,c,ch,h,o,e,d0,b0=map(sum,zip(*(r[m][3:]for r in rows.values())))
  print('%4d %+.4f %.4f %2d/%2d %+.2f %+.2f %.2f %.2f %.3f %.2f'%(m,st.mean(x),st.stdev(x)/len(x)**.5,sum(a>1.e-7 for a in x),sum(a< -1.e-7 for a in x),st.mean(l),st.mean(k),100*h/c,100*e/max(1,o),100*(b0+d0)/max(1,e),100*b0/max(1,b0+d0)),
     *['%+.3f'%st.mean(r[m][0]-r[0][0]for (t,c),r in rows.items()if t==tag)for tag in tags])
 assess(tags,['kagu_min','dunlin_min','spoonbill_min','v38_original','v36d','spinnaker','woodstar_min','triller_min','broadbill_min','confluence:0','confluence:1','confluence:10','confluence:139'])
if __name__=='__main__':measure(sys.argv[1:])
