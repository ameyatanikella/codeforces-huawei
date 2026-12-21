from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict)
 for tag in tags:
  for rec in csv.DictReader((d/(tag+'.csv')).open()):
   c,n,s=rec['case'],rec['name'],float(rec['points'])
   assert s>0,(tag,c,n)
   if not n.startswith('pendulum:'):continue
   m=int(n.split(':')[1])
   line=next(l for l in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('pendulum '))
   it,ac,count,verified,norm,xb,xr,db,dr=map(float,line.split()[1:])
   assert count>0 and abs(xb)<=db+1.e-6 and abs(xr)<=dr+1.e-6 and it>ac>0
   if m&32768:assert verified>0
   if not m&7:assert db+dr<1e-7
   rows[tag,c][m&32767]=[25*s,100*math.log(it),100*math.log(ac),verified,norm/count*1000,100*db/count,100*dr/count,100*xb/count,100*xr/count]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(x)==modes for x in rows.values())
 print(len(rows),'cases',len(modes),'policies',int(sum(q[3]for v in rows.values()for q in v.values())),'move checks')
 print(' mode  gain    SE  W/L  logWork logPaid  drift absBill absRisk meanBill meanRisk  panels')
 for m in modes:
  diff,work,paid=map(list,zip(*([u-v for u,v in zip(r[m][:3],r[0][:3])]for r in rows.values())))
  print('%5d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(diff),st.stdev(diff)/len(diff)**.5,sum(x>1.e-7 for x in diff),sum(x< -1.e-7 for x in diff),st.mean(work),st.mean(paid)),
    *['%+.3f'%st.mean(r[m][idx]for r in rows.values())for idx in range(4,9)],
    *['%+.3f'%st.mean(r[m][0]-r[0][0]for (t,c),r in rows.items()if t==tag)for tag in tags])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','spoonbill_min','honeyguide_min','rosefinch_min','thrasher_min','pendulum:0','pendulum:1','pendulum:2','pendulum:4'])
if __name__=='__main__':analyze(sys.argv[1:])
