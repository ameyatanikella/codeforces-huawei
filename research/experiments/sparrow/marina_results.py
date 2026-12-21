from release_pairs import *
b=Path('bin/sparrow')
def study(tags):
 rows=defaultdict(dict)
 for t in tags:
  for v in csv.DictReader((d/(t+'.csv')).open()):
   c,n,s=v['case'],v['name'],float(v['points'])
   assert s>0,(c,n,s)
   if not n.startswith('marina:'):continue
   m=int(n.split(':')[1])
   l=next(x for x in (b/t/(c+'_'+n+'.log')).read_text().splitlines()if x.startswith('marina '))
   it,ac,tries,wins,altered,paid,seen,g,h=map(float,l.split()[1:])
   assert 0<ac<=it and 0<=wins<=tries and 0<=altered<=paid and g>=0 and h>=0
   if m&32768:assert seen>0
   else:assert seen==0
   if not m&3:assert altered==0 and g==h
   rows[t,c][m&32767]=[25*s,100*math.log(it),100*math.log(ac),tries,wins,altered,paid,seen,g,h]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(x)==modes for x in rows.values())
 print(len(rows),'cases',len(modes),'policies',int(sum(v[7]for r in rows.values()for v in r.values())),'integrity checks')
 print('  pair  gain    SE   wins/losses logWork% logAccepted% repair% changed% creditRatio% panels')
 for i,j in [(k,0)for k in modes]+[(1,2),(65,1),(81,65),(129,1),(257,1),(513,1),(1025,1),(1025,1026)]:
  if i not in modes or j not in modes:continue
  tries,wins,altered,paid,seen,base,total=map(sum,zip(*(r[i][3:]for r in rows.values())))
  s,r,a=map(list,zip(*([u-v for u,v in zip(row[i][:3],row[j][:3])]for row in rows.values())))
  print('%4d/%d %+.4f %.4f %2d/%2d %+.2f %+.2f %.3f %.3f %.4f'%(i,j,st.mean(s),st.stdev(s)/len(s)**.5,sum(v>1e-7 for v in s),sum(v< -1.e-7 for v in s),st.mean(r),st.mean(a),100*wins/max(1,tries),100*altered/max(1,paid),100*total/max(base,1.e-10)),
   *['%+.3f'%st.mean(row[i][0]-row[j][0]for(t,c),row in rows.items()if t==tag)for tag in tags])
 assess(tags,['kagu_min','spoonbill_min','dunlin_min','v38_original','v36d','spinnaker','fieldfare_min','catbird_min','forktail_min','marina:0','marina:1','marina:2','marina:81'])
if __name__=='__main__':study(sys.argv[1:])
