from release_pairs import *
b=Path('bin/sparrow')
def audit(tags):
 by=defaultdict(list);overall=[]
 for t in tags:
  for r in csv.DictReader((d/(t+'.csv')).open()):
   if 'stats'in r:z=r['stats'];m=int(r['arm']);df=float(r['delta'])
   else:
    if not r['name'].startswith('stow:'):continue
    m=int(r['name'].partition(':')[2]);df=None
    assert float(r['points'])>0
    z=(b/t/(r['case']+'_'+r['name']+'.log')).read_text()
   q=next(l.split()[1:]for l in z.splitlines()if l.startswith('stow '))
   mode,calls,done,changed,improved,total,cells,checks=map(int,q[:8])
   benefit,spent=map(float,q[-2:])
   assert mode==m and calls>=done>=improved>=0 and changed>=0 and cells>=0 and benefit>=0
   if m&65536:assert done==checks
   if df is not None:assert abs(benefit-df)<1.e-6,(benefit,df,m)
   by[m].append((calls,done,changed,improved,total,cells,checks,benefit,spent))
   overall.append(by[m][-1])
 assert overall
 print('runs',len(overall),'DP calls %d, complete %d, changed positions %d, strict improvements %d, positions processed %d, states %d, differential checks %d'%tuple(sum(q)for q in list(zip(*overall))[:7]))
 print('mode  N solves  direct gain/25  SE   improved cases  ms')
 for m,v in sorted(by.items()):
  a=[25*z[7]for z in v]
  print('%6d %3d %5.1f    %+.5f   %.5f   %3d    %.3f'%(m,len(a),st.mean(z[1]for z in v),st.mean(a),st.stdev(a)/len(a)**.5,sum(t>1.e-7 for t in a),st.mean(z[-1]for z in v)*1000))
if __name__=='__main__':audit(sys.argv[1:])
