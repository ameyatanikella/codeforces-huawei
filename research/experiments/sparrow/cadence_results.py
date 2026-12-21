from release_pairs import *
b=Path('bin/sparrow')
def study(tags):
 rows=defaultdict(dict)
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   c,n,s=r['case'],r['name'],float(r['points']);assert s>0
   if not n.startswith('cadence:'):continue
   m=int(n.split(':')[1])
   f=b/t/(c+'_'+n+'.log')
   it,ac,*nums=map(float,next(l.split()[1:]for l in f.read_text().splitlines()if l.startswith('cadence ')))
   assert len(nums)==24 and it>ac>0
   groups=[nums[k:k+6]for k in range(0,24,6)]
   assert sum(a[0]for a in groups)==(int(it)-1)//8192
   def ratio(j):return [u[j]/max(1.,u[0]) for u in groups]
   rows[t,c][m]=[s*25,100*math.log(it),100*math.log(ac),*ratio(4),*ratio(2),*ratio(1)]
 modes=sorted(next(iter(rows.values())))
 assert all(sorted(z)==modes for z in rows.values())
 print(len(rows),'cases',len(modes),'directions')
 print('mode gain SE W/L log steps log accepted | target factors | cost ratios | budget percent per interval')
 for m in modes:
  a,f,g=map(list,zip(*[[u-v for u,v in zip(r[m][:3],r[0][:3])]for r in rows.values()]))
  print('%4d %+.4f %.4f %2d/%2d %+.2f %+.2f'%(m,st.mean(a),st.stdev(a)/len(a)**.5,sum(x>1.e-7 for x in a),sum(x< -1.e-7 for x in a),st.mean(f),st.mean(g)),
    *['%.2f'%(st.mean(r[m][j]for r in rows.values())*(100 if j>=11 else 1))for j in range(3,15)])
 assess(tags,['kagu_min','dunlin_min','v38_original','v36d','spinnaker','gallinule_min','cadence:0'])
if __name__=='__main__':study(sys.argv[1:])
