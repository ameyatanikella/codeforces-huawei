from release_pairs import *
b=Path('bin/sparrow')
def analyze(tags):
 q=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   c,n,s=r['case'],r['name'],float(r['points'])
   assert s>0
   if not n.startswith('viaduct:'):continue
   mode=int(n.split(':')[1])
   f=b/t/(c+'_'+n+'.log')
   it,ac,rows,flips,checks=map(int,next(l.split()[1:]for l in f.read_text().splitlines()if l.startswith('viaduct ')))
   assert it>ac>0 and 0<=flips<=rows and (not(mode&8192)or 2*(rows//256)==checks)
   q[t,c][mode&8191]=[s*25,100*math.log(it),100*math.log(ac),flips*100/max(1,rows),checks]
 print(len(q),'cases',sum(u[4]for v in q.values()for u in v.values()),'rotation cross checks')
 print('mode mean SE W/L log steps log accepted %flips')
 for k in sorted(next(iter(q.values()))):
  x,y,z=map(list,zip(*[[p-r for p,r in zip(g[k][:3],g[0][:3])]for g in q.values()]))
  print('%5d %+.4f %.4f %2d/%2d %+.2f %+.2f %.3f'%(k,st.mean(x),st.stdev(x)/len(x)**.5,sum(t>1.e-7 for t in x),sum(t< -1.e-7 for t in x),st.mean(y),st.mean(z),st.mean(g[k][3]for g in q.values())))
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','spoonbill_min'])
if __name__=='__main__':analyze(sys.argv[1:])
