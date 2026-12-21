"""Direct test against inactive mode. Statistics on generated proposals
and completed repairs are reported separately from the final scores."""
from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict);checks=0
 for tag in tags:
  for rec in csv.DictReader((d/(tag+'.csv')).open()):
   c,n,s=rec['case'],rec['name'],float(rec['points'])
   assert s>0,(tag,c,n)
   if not n.startswith('tidal:'):continue
   m=int(n.split(':')[1]);verify=m&8192;m&=8191
   ln=next(l for l in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('tidal '))
   it,ac,q,h,old,fan,v,hit,ask,win=map(int,ln.split()[1:])
   assert it>ac>0 and it>=q>=max(h,old,fan,ask,hit) and ac>=hit+win and ask>=win
   if verify:assert v==q//32
   checks+=v
   rows[tag,c][m]=[25*s,100*math.log(it),100*math.log(ac),100*q/it,100*h/max(q,1),100*old/max(q,1),100*fan/max(q,1),100*(hit+win)/ac,100*ask/max(q,1),100*win/max(ask,1)]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(r)==modes for r in rows.values())
 print(len(rows),'cases',len(modes),'modes',checks,'directed edge checks')
 print(' mode gain SE W/L logWork logPaid %moved idle old fan taken asked won panels')
 for m in modes:
  diff,work,paid=map(list,zip(*([u-v for u,v in zip(r[m][:3],r[0][:3])]for r in rows.values())))
  print('%5d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(diff),st.stdev(diff)/len(diff)**.5,sum(x>1.e-7 for x in diff),sum(x< -1.e-7 for x in diff),st.mean(work),st.mean(paid)),
    *['%.2f'%st.mean(r[m][i]for r in rows.values())for i in range(3,10)],
    *['%+.3f'%st.mean(r[m][0]-r[0][0]for(t,c),r in rows.items()if t==tag)for tag in tags])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','spoonbill_min']+['tidal:'+str(m)for m in modes])
if __name__=='__main__':analyze(sys.argv[1:])
