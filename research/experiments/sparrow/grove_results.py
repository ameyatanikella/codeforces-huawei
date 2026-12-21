from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict)
 for tag in tags:
  for rec in csv.DictReader((d/(tag+'.csv')).open()):
   c,n,s=rec['case'],rec['name'],float(rec['points'])
   assert s>0,(tag,c,n)
   if not n.startswith('grove:'):continue
   m=int(n.split(':')[1])
   line=next(l for l in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('grove '))
   it,ac,start,pairs,take,cyc,units,checks,best,wins=map(int,line.split()[1:])
   assert it>ac>0 and start>=take>=cyc>=0 and min(checks,wins,best)>=0 and max(wins,best)<=take
   if m&32768:assert checks==pairs//256
   if m&2:assert cyc==0
   if not m&3:assert start==0
   rows[tag,c][m&32767]=[25*s,100*math.log(it),100*math.log(ac),start,pairs,take,cyc,units,checks,best,wins]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(x)==modes for x in rows.values())
 print(len(rows),'cases',len(modes),'policies',sum(q[8]for v in rows.values()for q in v.values()),'rescore checks')
 print(' mode   gain    SE   W/L  logWork logPaid starts pairs moves multi agents checks best positive  panels')
 for m in modes:
  diff,work,paid=map(list,zip(*([u-v for u,v in zip(r[m][:3],r[0][:3])]for r in rows.values())))
  print('%5d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(diff),st.stdev(diff)/len(diff)**.5,sum(x>1.e-7 for x in diff),sum(x< -1.e-7 for x in diff),st.mean(work),st.mean(paid)),
    *[sum(r[m][i]for r in rows.values())for i in range(3,11)],
    *['%+.3f'%st.mean(r[m][0]-r[0][0]for(t,c),r in rows.items()if t==tag)for tag in tags])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','spoonbill_min','shama_min','tattler_min','crake_min','grove:0','grove:1','grove:2','grove:9','grove:129'])
if __name__=='__main__':analyze(sys.argv[1:])
