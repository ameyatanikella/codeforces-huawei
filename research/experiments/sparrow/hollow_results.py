from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 rows=defaultdict(dict)
 for tag in tags:
  for rec in csv.DictReader((d/(tag+'.csv')).open()):
   c,n,s=rec['case'],rec['name'],float(rec['points'])
   assert s>0,(tag,c,n)
   if not n.startswith('hollow:'):continue
   m=int(n.split(':')[1])
   line=next(l for l in (b/tag/(c+'_'+n+'.log')).read_text().splitlines()if l.startswith('hollow '))
   it,ac,put,asked,change,recent,prior=map(int,line.split()[1:])
   assert it>ac>0 and put>0 and min(asked,change,recent,prior)>=0 and max(change,recent,prior)<=asked
   if m&7==1:assert recent==asked
   if m&7==2:assert prior==asked
   if not m&7:assert asked==0
   rows[tag,c][m&32767]=[25*s,100*math.log(it),100*math.log(ac),100*asked/it,100*change/it,100*recent/max(1,asked),100*prior/max(1,asked),put/ac,asked]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(x)==modes for x in rows.values())
 print(len(rows),'cases',len(modes),'policies',sum(q[-1]for v in rows.values()for q in v.values()),'root selection checks')
 print(' mode gain SE W/L logWork logPaid %sample %changed %new %old writes panels')
 for m in modes:
  diff,work,paid=map(list,zip(*([u-v for u,v in zip(r[m][:3],r[0][:3])]for r in rows.values())))
  print('%5d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(diff),st.stdev(diff)/len(diff)**.5,sum(x>1.e-7 for x in diff),sum(x< -1.e-7 for x in diff),st.mean(work),st.mean(paid)),
    *['%.2f'%st.mean(r[m][i]for r in rows.values())for i in range(3,8)],
    *['%+.3f'%st.mean(r[m][0]-r[0][0]for(t,c),r in rows.items()if t==tag)for tag in tags])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','spoonbill_min','serin_min','pewee_min','shrikebill_min','hollow:0','hollow:1','hollow:2','hollow:3','hollow:4'])
if __name__=='__main__':analyze(sys.argv[1:])
